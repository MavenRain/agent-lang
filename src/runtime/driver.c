/* The IO driver (S5 Q6 (a)): v := main; then out v (1 fuel). ret ends the
   run, tau t gives v := t, and an operation runs, then v := k r. The
   driver finds the layer constructors by name once at the start. A
   filesystem operation (S6) gives inl of the text `NAME: PATH: TEXT`
   (Q12 (a)) or inr of the value: a value, not an exit. ollama (S7) gives
   inl of `ollama: URL: TEXT` (Q18 (a)) or inr of the response objects. */
#define _POSIX_C_SOURCE 200809L
/* moveExcl: renamex_np (macOS) and renameat2 (Linux) are not POSIX. */
#ifdef __APPLE__
#define _DARWIN_C_SOURCE
#else
#define _GNU_SOURCE
#endif
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <fnmatch.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#include "front/jsontext.h"
#include "runtime/driver.h"

typedef struct {
  uint32_t io;
  uint32_t ret;
  uint32_t tau;
  uint32_t read_line;
  uint32_t write;
  uint32_t args;
  uint32_t list_dir;
  uint32_t find;
  uint32_t read_file;
  uint32_t search;
  uint32_t disk_usage;
  uint32_t make_dir;
  uint32_t move;
  uint32_t copy;
  uint32_t trash;
  uint32_t ollama;
  uint32_t stat;
  uint32_t real_path;
  uint32_t now;
  uint32_t read_file_max;
  uint32_t move_excl;
  uint32_t append_log;
  uint32_t confirm;
  uint32_t get_env;
  uint32_t find_max;
  uint32_t search_max;
  uint32_t tree_size;
  uint32_t jbool;
  uint32_t jnum;
  uint32_t jstr;
  uint32_t jarr;
  uint32_t jobj;
  uint32_t jl_nil;
  uint32_t jl_cons;
  uint32_t jf_nil;
  uint32_t jf_cons;
} IoNames;

/* The object keys, in the PLAN 6.2 order of each object (kickoff 1.3). */
typedef enum { KEY_NAME, KEY_KIND, KEY_PATH, KEY_LINE, KEY_TEXT, KEY_TOTAL, KEY_FREE, KEY_AVAILABLE, KEY_SIZE, KEY_MTIME, KEY_HITS, KEY_FILES, KEY_CUT, KEY_SKIPPED, KEY_DIRS, KEY_BYTES, KEY_COUNT } Key;

/* The listDir kinds (S6 Q16 (a)), from lstat. */
typedef enum { KIND_FILE, KIND_DIR, KIND_LINK, KIND_OTHER, KIND_COUNT } Kind;

static const char *const key_names[KEY_COUNT] = {"name", "kind", "path", "line", "text", "total", "free", "available", "size", "mtime", "hits", "files", "cut", "skipped", "dirs", "bytes"};
static const char *const kind_names[KIND_COUNT] = {"file", "dir", "link", "other"};

/* The environment and the values that each response shares: one key
   text for each key and run (S6 Q14 (a)). */
typedef struct {
  const IoEnv *env;
  const Value *key[KEY_COUNT];
  const Value *kind[KIND_COUNT];
  const Value *jl_nil;
  const Value *jf_nil;
} IoRun;

typedef enum {
  LAYER_RET,
  LAYER_TAU,
  LAYER_READ_LINE,
  LAYER_WRITE,
  LAYER_ARGS,
  LAYER_LIST_DIR,
  LAYER_FIND,
  LAYER_READ_FILE,
  LAYER_SEARCH,
  LAYER_DISK_USAGE,
  LAYER_MAKE_DIR,
  LAYER_MOVE,
  LAYER_COPY,
  LAYER_TRASH,
  LAYER_OLLAMA,
  LAYER_STAT,
  LAYER_REAL_PATH,
  LAYER_NOW,
  LAYER_READ_FILE_MAX,
  LAYER_FIND_MAX,
  LAYER_SEARCH_MAX,
  LAYER_TREE_SIZE,
  LAYER_MOVE_EXCL,
  LAYER_APPEND_LOG,
  LAYER_CONFIRM,
  LAYER_GET_ENV,
  LAYER_OTHER
} Layer;

static int find_family(const Machine *m, const char *name, uint32_t *out) {
  for (uint32_t i = 0; i < m->family_count; i++) {
    if (strcmp(m->families[i].name, name) == 0) {
      *out = i;
      return 1;
    }
  }
  return 0;
}

/* Finds the constructor NAME of FAMILY with FIELDS point fields. */
static int find_ctor(const Machine *m, uint32_t family, const char *name, uint32_t fields, uint32_t *out) {
  for (uint32_t i = 0; i < m->ctor_count; i++) {
    if (m->ctors[i].family == family && m->ctors[i].field_count == fields && strcmp(m->ctors[i].name, name) == 0) {
      *out = i;
      return 1;
    }
  }
  return 0;
}

int io_family(const Machine *m, uint32_t *out) {
  return find_family(m, "IO", out) && m->families[*out].cofamily && m->families[*out].param_count == 1u;
}

int io_main(Machine *m, uint32_t *index) {
  for (uint32_t i = 0; i < m->def_count; i++) {
    if (strcmp(m->defs[i].name, "main") == 0) {
      *index = i;
      m->def = m->defs[i].name;
      return 1;
    }
  }
  return diag_fail(m->diag, "BUILD_MAIN", NULL, "the program has no definition main");
}

static int io_names(const Machine *m, IoNames *n) {
  uint32_t layer = 0;
  uint32_t json = 0;
  uint32_t list = 0;
  uint32_t fields = 0;
  int ok = io_family(m, &n->io);
  layer = ok ? m->families[n->io].layer : 0u;
  ok = ok && find_ctor(m, layer, "ret", 1u, &n->ret) && find_ctor(m, layer, "tau", 1u, &n->tau)
    && find_ctor(m, layer, "readLineOp", 1u, &n->read_line) && find_ctor(m, layer, "writeOp", 2u, &n->write)
    && find_ctor(m, layer, "argsOp", 1u, &n->args)
    && find_ctor(m, layer, "listDirOp", 2u, &n->list_dir) && find_ctor(m, layer, "findOp", 3u, &n->find)
    && find_ctor(m, layer, "readFileOp", 2u, &n->read_file) && find_ctor(m, layer, "searchOp", 3u, &n->search)
    && find_ctor(m, layer, "diskUsageOp", 2u, &n->disk_usage)
    && find_ctor(m, layer, "makeDirOp", 2u, &n->make_dir) && find_ctor(m, layer, "moveOp", 3u, &n->move)
    && find_ctor(m, layer, "copyOp", 3u, &n->copy) && find_ctor(m, layer, "trashOp", 2u, &n->trash)
    && find_ctor(m, layer, "ollamaOp", 3u, &n->ollama)
    && find_ctor(m, layer, "statOp", 2u, &n->stat) && find_ctor(m, layer, "realPathOp", 2u, &n->real_path)
    && find_ctor(m, layer, "nowOp", 1u, &n->now) && find_ctor(m, layer, "readFileMaxOp", 3u, &n->read_file_max)
    && find_ctor(m, layer, "moveExclOp", 3u, &n->move_excl) && find_ctor(m, layer, "appendLogOp", 2u, &n->append_log)
    && find_ctor(m, layer, "confirmOp", 2u, &n->confirm) && find_ctor(m, layer, "getEnvOp", 2u, &n->get_env)
    && find_ctor(m, layer, "findMaxOp", 4u, &n->find_max) && find_ctor(m, layer, "searchMaxOp", 4u, &n->search_max)
    && find_ctor(m, layer, "treeSizeOp", 3u, &n->tree_size)
    && find_family(m, "Json", &json) && find_family(m, "JsonList", &list) && find_family(m, "JsonFields", &fields)
    && find_ctor(m, json, "jbool", 1u, &n->jbool) && find_ctor(m, json, "jnum", 1u, &n->jnum) && find_ctor(m, json, "jstr", 1u, &n->jstr)
    && find_ctor(m, json, "jarr", 1u, &n->jarr) && find_ctor(m, json, "jobj", 1u, &n->jobj)
    && find_ctor(m, list, "jlNil", 0u, &n->jl_nil) && find_ctor(m, list, "jlCons", 2u, &n->jl_cons)
    && find_ctor(m, fields, "jfNil", 0u, &n->jf_nil) && find_ctor(m, fields, "jfCons", 3u, &n->jf_cons);
  return ok ? 1 : diag_fail(m->diag, "INTERNAL", m->def, "the domain has no IO layer of the S6b shape");
}

static Layer layer_of(const IoNames *n, const Value *layer) {
  if (!val_is(layer, OP_CTOR)) return LAYER_OTHER;
  if (layer->inst == n->ret) return LAYER_RET;
  if (layer->inst == n->tau) return LAYER_TAU;
  if (layer->inst == n->read_line) return LAYER_READ_LINE;
  if (layer->inst == n->write) return LAYER_WRITE;
  if (layer->inst == n->args) return LAYER_ARGS;
  if (layer->inst == n->list_dir) return LAYER_LIST_DIR;
  if (layer->inst == n->find) return LAYER_FIND;
  if (layer->inst == n->read_file) return LAYER_READ_FILE;
  if (layer->inst == n->search) return LAYER_SEARCH;
  if (layer->inst == n->disk_usage) return LAYER_DISK_USAGE;
  if (layer->inst == n->make_dir) return LAYER_MAKE_DIR;
  if (layer->inst == n->move) return LAYER_MOVE;
  if (layer->inst == n->copy) return LAYER_COPY;
  if (layer->inst == n->trash) return LAYER_TRASH;
  if (layer->inst == n->ollama) return LAYER_OLLAMA;
  if (layer->inst == n->stat) return LAYER_STAT;
  if (layer->inst == n->real_path) return LAYER_REAL_PATH;
  if (layer->inst == n->now) return LAYER_NOW;
  if (layer->inst == n->read_file_max) return LAYER_READ_FILE_MAX;
  if (layer->inst == n->find_max) return LAYER_FIND_MAX;
  if (layer->inst == n->search_max) return LAYER_SEARCH_MAX;
  if (layer->inst == n->tree_size) return LAYER_TREE_SIZE;
  if (layer->inst == n->move_excl) return LAYER_MOVE_EXCL;
  if (layer->inst == n->append_log) return LAYER_APPEND_LOG;
  if (layer->inst == n->confirm) return LAYER_CONFIRM;
  if (layer->inst == n->get_env) return LAYER_GET_ENV;
  return LAYER_OTHER;
}

/* readLine: some of the next line without its \n, or none at the end of
   the input or after a read error. */
static const Value *read_line(Machine *m, FILE *in) {
  char *line = NULL;
  size_t cap = 0;
  ssize_t got = getline(&line, &cap, in);
  size_t len = got > 0 ? (size_t)got : 0u;
  size_t keep = len > 0u && line[len - 1u] == '\n' ? len - 1u : len;
  char *copy = got < 0 ? NULL : arena_alloc(m->arena, keep + 1u);
  const Value *text = NULL;
  if (copy != NULL) {
    memcpy(copy, line, keep);
    copy[keep] = '\0';
    text = val_text(m, copy, keep);
  }
  free(line);
  if (got < 0) return val_make(m, OP_NONE, 0, 0, NULL, NULL, NULL);
  if (text == NULL) {
    diag_fail(m->diag, "OOM", m->def, "no memory for a line of %zu bytes", keep);
    return NULL;
  }
  return val_make(m, OP_SOME, 0, 1, text, NULL, NULL);
}

/* args: jarr of jstr of each argument after the program name. */
static const Value *args_json(Machine *m, const IoNames *n, int argc, char *const *argv) {
  const Value *list = val_ctor(m, n->jl_nil, NULL, 0u);
  for (int i = argc - 1; i >= 1 && list != NULL; i--) {
    const Value *text = val_text(m, argv[i], strlen(argv[i]));
    const Value *str = text == NULL ? NULL : val_ctor(m, n->jstr, &text, 1u);
    const Value *cell[2] = {str, list};
    list = str == NULL ? NULL : val_ctor(m, n->jl_cons, cell, 2u);
  }
  return list == NULL ? NULL : val_ctor(m, n->jarr, &list, 1u);
}

/* write: all the bytes of the text, then fflush. */
static int write_text(Machine *m, const Value *text, FILE *out) {
  if (text->kind != VAL_TEXT) return diag_fail(m->diag, "INTERNAL", m->def, "write got a value that is not a text");
  size_t count = fwrite(text->name, 1, (size_t)text->nat, out);
  int flushed = fflush(out);
  return count == text->nat && flushed == 0 ? 1 : diag_fail(m->diag, "IO_WRITE", m->def, "cannot write %llu bytes", (unsigned long long)text->nat);
}

/* A Text of the LEN bytes at BYTES, copied into the arena. */
static const Value *arena_text(Machine *m, const char *bytes, size_t len) {
  char *copy = arena_alloc(m->arena, len + 1u);
  if (copy == NULL) {
    diag_fail(m->diag, "OOM", m->def, "no memory for a text of %zu bytes", len);
    return NULL;
  }
  if (len > 0u) memcpy(copy, bytes, len);
  copy[len] = '\0';
  return val_text(m, copy, len);
}

/* The Json makers. Each gives NULL when an argument is NULL (after an OOM
   diagnostic). */
static const Value *json_str(Machine *m, const IoNames *n, const Value *text) {
  return text == NULL ? NULL : val_ctor(m, n->jstr, &text, 1u);
}

/* jnum (inl N) when N is at most INT64_MAX, else jnum (inr) of the
   decimal text (S6 Q9 (a), O10 (a)). */
static const Value *json_num(Machine *m, const IoNames *n, uint64_t value) {
  char digits[24];
  int len = snprintf(digits, sizeof digits, "%llu", (unsigned long long)value);
  int small = value <= (uint64_t)INT64_MAX;
  const Value *num = small ? val_int64(m, (int64_t)value) : arena_text(m, digits, (size_t)len);
  const Value *sum = num == NULL ? NULL : val_make(m, small ? OP_INL : OP_INR, 0, 1, num, NULL, NULL);
  return sum == NULL ? NULL : val_ctor(m, n->jnum, &sum, 1u);
}

static const Value *json_cons(Machine *m, const IoNames *n, const Value *head, const Value *tail) {
  const Value *cell[2] = {head, tail};
  return head == NULL || tail == NULL ? NULL : val_ctor(m, n->jl_cons, cell, 2u);
}

/* jfCons KEY VALUE TAIL. */
static const Value *json_field(Machine *m, const IoNames *n, const Value *key, const Value *value, const Value *tail) {
  const Value *cell[3] = {key, value, tail};
  return value == NULL || tail == NULL ? NULL : val_ctor(m, n->jf_cons, cell, 3u);
}

static const Value *json_wrap(Machine *m, uint32_t ctor, const Value *inner) {
  return inner == NULL ? NULL : val_ctor(m, ctor, &inner, 1u);
}

/* inr V: the value of an operation. */
static const Value *fs_ok(Machine *m, const Value *v) {
  return v == NULL ? NULL : val_make(m, OP_INR, 0, 1, v, NULL, NULL);
}

/* inl of `NAME: PATH: DETAIL`, or of `NAME: DETAIL` when PATH is NULL
   (S6 Q12 (a)). */
static const Value *fs_fail(Machine *m, const char *name, const char *path, const char *detail) {
  int len = path == NULL ? snprintf(NULL, 0, "%s: %s", name, detail) : snprintf(NULL, 0, "%s: %s: %s", name, path, detail);
  char *bytes = len < 0 ? NULL : arena_alloc(m->arena, (size_t)len + 1u);
  const Value *text = NULL;
  if (bytes == NULL) {
    diag_fail(m->diag, "OOM", m->def, "no memory for the error text of %s", name);
    return NULL;
  }
  if (path == NULL)
    snprintf(bytes, (size_t)len + 1u, "%s: %s", name, detail);
  else
    snprintf(bytes, (size_t)len + 1u, "%s: %s: %s", name, path, detail);
  text = val_text(m, bytes, (size_t)len);
  return text == NULL ? NULL : val_make(m, OP_INL, 0, 1, text, NULL, NULL);
}

/* The Text TEXT as a NUL ended copy in the arena (kickoff 1.2). Gives 0
   after a diagnostic. *OUT is NULL when the text holds a NUL byte: the
   operation then gives inl. */
static int fs_text(Machine *m, const Value *text, const char **out) {
  char *copy = NULL;
  *out = NULL;
  if (text->kind != VAL_TEXT) return diag_fail(m->diag, "INTERNAL", m->def, "a filesystem operation got a value that is not a text");
  if (text->nat > 0u && memchr(text->name, '\0', (size_t)text->nat) != NULL) return 1;
  copy = arena_alloc(m->arena, (size_t)text->nat + 1u);
  if (copy == NULL) return diag_fail(m->diag, "OOM", m->def, "no memory for a path of %llu bytes", (unsigned long long)text->nat);
  if (text->nat > 0u) memcpy(copy, text->name, (size_t)text->nat);
  copy[text->nat] = '\0';
  *out = copy;
  return 1;
}

/* An entry of a walk: the path (malloc'd), the offset of its base name
   and its kind from lstat. */
typedef struct {
  char *path;
  size_t base;
  Kind kind;
} FsEntry;

/* The entries of a walk, and the first error: errno at the path FAILED
   (malloc'd; NULL when no copy was possible). ERROR 0: no error. */
typedef struct {
  FsEntry *items;
  size_t count;
  size_t cap;
  char *failed;
  int error;
} FsList;

static void fs_free(FsList *l) {
  for (size_t i = 0; i < l->count; i++) free(l->items[i].path);
  free(l->items);
  free(l->failed);
}

/* Records the first error, errno ERROR at PATH. Gives 0. */
static int fs_error(FsList *l, const char *path, int error) {
  if (l->error == 0) {
    l->failed = strdup(path);
    l->error = error;
  }
  return 0;
}

/* Adds PATH (malloc'd; the list takes it) to L. Gives 0 after an error. */
static int fs_push(FsList *l, char *path, size_t base, Kind kind) {
  if (l->count == l->cap) {
    size_t cap = l->cap == 0u ? 64u : l->cap * 2u;
    FsEntry *items = cap < l->cap ? NULL : realloc(l->items, cap * sizeof *items);
    if (items == NULL) {
      fs_error(l, path, ENOMEM);
      free(path);
      return 0;
    }
    l->items = items;
    l->cap = cap;
  }
  l->items[l->count].path = path;
  l->items[l->count].base = base;
  l->items[l->count].kind = kind;
  l->count++;
  return 1;
}

static Kind kind_of(mode_t mode) {
  if (S_ISREG(mode)) return KIND_FILE;
  if (S_ISDIR(mode)) return KIND_DIR;
  if (S_ISLNK(mode)) return KIND_LINK;
  return KIND_OTHER;
}

/* Inspect the final root component without following a link, including
   when the caller appends slashes. Keep ENOTDIR for a file with a slash. */
static int fs_root_stat(const char *path, struct stat *st) {
  size_t len = strlen(path);
  char *trimmed = NULL;
  int error;
  while (len > 1u && path[len - 1u] == '/') len--;
  if (path[len] != '\0') {
    trimmed = strndup(path, len);
    if (trimmed == NULL) return ENOMEM;
  }
  error = lstat(trimmed == NULL ? path : trimmed, st) == 0 ? 0 : errno;
  if (error == 0 && trimmed != NULL && !S_ISDIR(st->st_mode) && !S_ISLNK(st->st_mode)) error = ENOTDIR;
  free(trimmed);
  return error;
}

static int fs_walk(FsList *l, const char *dir, int deep);

/* Adds DIR/NAME to L with its kind from lstat (S6 Q11 (a): no link is
   followed). DEEP walks a directory too. */
static int fs_entry(FsList *l, const char *dir, const char *name, int deep) {
  size_t a = strlen(dir);
  size_t b = strlen(name);
  char *path = malloc(a + b + 2u);
  struct stat st;
  Kind kind = KIND_OTHER;
  if (path == NULL) return fs_error(l, dir, ENOMEM);
  memcpy(path, dir, a);
  path[a] = '/';
  memcpy(path + a + 1u, name, b + 1u);
  if (lstat(path, &st) != 0) {
    fs_error(l, path, errno);
    free(path);
    return 0;
  }
  kind = kind_of(st.st_mode);
  return fs_push(l, path, a + 1u, kind) && (!deep || kind != KIND_DIR || fs_walk(l, path, deep));
}

/* Adds each entry of the directory DIR to L, without . and .. (the
   probe: readdir gives both). The path of an entry is DIR, a '/', then
   the name (S6 Q16 (a)). DEEP walks each directory from lstat (never a
   link, Q11 (a)). */
static int fs_walk(FsList *l, const char *dir, int deep) {
  struct stat st;
  int error = fs_root_stat(dir, &st);
  DIR *d;
  struct dirent *e = NULL;
  int ok = 1;
  if (error != 0) return fs_error(l, dir, error);
  if (!S_ISDIR(st.st_mode)) return fs_error(l, dir, ENOTDIR);
  d = opendir(dir);
  if (d == NULL) return fs_error(l, dir, errno);
  while (ok && (errno = 0, e = readdir(d)) != NULL)
    if (strcmp(e->d_name, ".") != 0 && strcmp(e->d_name, "..") != 0) ok = fs_entry(l, dir, e->d_name, deep);
  if (ok && errno != 0) ok = fs_error(l, dir, errno);
  closedir(d);
  return ok;
}

/* Byte order of the paths (S6 Q10 (a)). */
static int fs_order(const void *a, const void *b) {
  return strcmp(((const FsEntry *)a)->path, ((const FsEntry *)b)->path);
}

/* Walks ROOT into L, sorted by path. Gives NULL when the walk is good, or
   the inl response of NAME (NULL after an OOM diagnostic: then *FAILED
   is 1). */
static const Value *fs_scan(Machine *m, const char *name, const char *root, int deep, FsList *l, int *failed) {
  const Value *response = NULL;
  *failed = 0;
  if (fs_walk(l, root, deep)) {
    if (l->count > 1u) qsort(l->items, l->count, sizeof *l->items, fs_order);
    return NULL;
  }
  response = fs_fail(m, name, l->failed != NULL ? l->failed : root, strerror(l->error));
  *failed = 1;
  return response;
}

/* All the bytes of PATH (Q11 (a): a link is followed), malloc'd. Gives 0,
   or errno. A directory gives EISDIR. */
static int fs_read(const char *path, char **bytes, size_t *len) {
  struct stat st;
  int fd = open(path, O_RDONLY);
  int error = 0;
  char *buf = NULL;
  size_t cap = 0;
  size_t used = 0;
  ssize_t got = 1;
  *bytes = NULL;
  *len = 0;
  if (fd < 0) return errno;
  if (fstat(fd, &st) != 0)
    error = errno;
  else if (S_ISDIR(st.st_mode))
    error = EISDIR;
  /* One byte more than the size: the read at the end gives 0 with no
     realloc. */
  cap = error == 0 && st.st_size > 0 ? (size_t)st.st_size + 1u : 4096u;
  buf = error == 0 ? malloc(cap) : NULL;
  if (error == 0 && buf == NULL) error = ENOMEM;
  while (error == 0 && got > 0) {
    if (used == cap) {
      char *grown = cap * 2u < cap ? NULL : realloc(buf, cap * 2u);
      if (grown == NULL)
        error = ENOMEM;
      else {
        buf = grown;
        cap *= 2u;
      }
    }
    got = error == 0 ? read(fd, buf + used, cap - used) : 0;
    if (got < 0)
      error = errno;
    else
      used += (size_t)got;
  }
  close(fd);
  if (error != 0) {
    free(buf);
    return error;
  }
  *bytes = buf;
  *len = used;
  return 0;
}

/* listDir (S6 row 2): the entries of PATH sorted by name, each
   {"name", "kind"}. */
static const Value *list_dir(Machine *m, const IoNames *n, const IoRun *run, const Value *arg) {
  const char *path = NULL;
  FsList l = {NULL, 0u, 0u, NULL, 0};
  const Value *list = run->jl_nil;
  const Value *response = NULL;
  int failed = 0;
  if (!fs_text(m, arg, &path)) return NULL;
  if (path == NULL) return fs_fail(m, "listDir", NULL, "the path holds a NUL byte");
  response = fs_scan(m, "listDir", path, 0, &l, &failed);
  for (size_t i = l.count; !failed && i > 0u && list != NULL; i--) {
    const FsEntry *e = &l.items[i - 1u];
    const Value *name = json_str(m, n, arena_text(m, e->path + e->base, strlen(e->path + e->base)));
    const Value *fields = json_field(m, n, run->key[KEY_NAME], name, json_field(m, n, run->key[KEY_KIND], run->kind[e->kind], run->jf_nil));
    list = json_cons(m, n, json_wrap(m, n->jobj, fields), list);
  }
  fs_free(&l);
  return failed ? response : fs_ok(m, json_wrap(m, n->jarr, list));
}

/* find (S6 row 4): the paths under ROOT whose base name matches GLOB
   (fnmatch flags 0: a `*` matches a leading dot, as find -name), sorted
   by the full path. The walk does not test the root, and a root that is
   not a directory gives ENOTDIR (Q16 (a)). */
static const Value *find_paths(Machine *m, const IoNames *n, const IoRun *run, const Value *root_arg, const Value *glob_arg) {
  const char *root = NULL;
  const char *glob = NULL;
  FsList l = {NULL, 0u, 0u, NULL, 0};
  const Value *list = run->jl_nil;
  const Value *response = NULL;
  int failed = 0;
  if (!fs_text(m, root_arg, &root) || !fs_text(m, glob_arg, &glob)) return NULL;
  if (root == NULL) return fs_fail(m, "find", NULL, "the path holds a NUL byte");
  if (glob == NULL) return fs_fail(m, "find", root, "the glob holds a NUL byte");
  response = fs_scan(m, "find", root, 1, &l, &failed);
  for (size_t i = l.count; !failed && i > 0u && list != NULL; i--) {
    const FsEntry *e = &l.items[i - 1u];
    if (fnmatch(glob, e->path + e->base, 0) == 0) list = json_cons(m, n, json_str(m, n, arena_text(m, e->path, strlen(e->path))), list);
  }
  fs_free(&l);
  return failed ? response : fs_ok(m, json_wrap(m, n->jarr, list));
}

/* readFile (S6 row 6): all the bytes of PATH; a NUL byte stays. */
static const Value *read_file(Machine *m, const Value *arg) {
  const char *path = NULL;
  char *bytes = NULL;
  size_t len = 0;
  int error = 0;
  const Value *text = NULL;
  if (!fs_text(m, arg, &path)) return NULL;
  if (path == NULL) return fs_fail(m, "readFile", NULL, "the path holds a NUL byte");
  error = fs_read(path, &bytes, &len);
  if (error != 0) return fs_fail(m, "readFile", path, strerror(error));
  text = arena_text(m, bytes, len);
  free(bytes);
  return fs_ok(m, text);
}

/* A match of search: the path text, the line number and the line text. */
typedef struct {
  const Value *path;
  uint64_t line;
  const Value *text;
} Hit;

typedef struct {
  Hit *items;
  size_t count;
  size_t cap;
} HitList;

static int hit_push(Machine *m, HitList *h, const Value *path, uint64_t line, const Value *text) {
  if (text == NULL) return 0;
  if (h->count == h->cap) {
    size_t cap = h->cap == 0u ? 64u : h->cap * 2u;
    Hit *items = cap < h->cap ? NULL : realloc(h->items, cap * sizeof *items);
    if (items == NULL) return diag_fail(m->diag, "OOM", m->def, "no memory for %zu search matches", h->count);
    h->items = items;
    h->cap = cap;
  }
  h->items[h->count].path = path;
  h->items[h->count].line = line;
  h->items[h->count].text = text;
  h->count++;
  return 1;
}

/* 1 when the LEN bytes at HAY hold the NEEDLE bytes: a byte compare (a
   line can hold a NUL byte, and memmem is not POSIX). */
static int holds_bytes(const char *hay, size_t len, const char *needle, size_t size) {
  for (size_t i = 0; size <= len && i <= len - size; i++)
    if (memcmp(hay + i, needle, size) == 0) return 1;
  return 0;
}

/* Adds the lines of the file PATH that hold NEEDLE to H. A file with a
   NUL byte in its first 8 KiB is skipped. Lines split at \n, the number
   from 1, the text without the \n (a \r stays, S6 Q5 (a)). Gives 0 after
   a diagnostic, and sets *ERROR at a read error. */
static int search_file(Machine *m, HitList *h, const char *path, const Value *needle, int *error) {
  char *bytes = NULL;
  size_t len = 0;
  size_t start = 0;
  uint64_t line = 1;
  const Value *path_text = NULL;
  int ok = 1;
  *error = fs_read(path, &bytes, &len);
  if (*error != 0) return 1;
  if (memchr(bytes, '\0', len < 8192u ? len : 8192u) == NULL) {
    while (ok && start < len) {
      const char *nl = memchr(bytes + start, '\n', len - start);
      size_t end = nl == NULL ? len : (size_t)(nl - bytes);
      if (holds_bytes(bytes + start, end - start, needle->name, (size_t)needle->nat)) {
        path_text = path_text != NULL ? path_text : arena_text(m, path, strlen(path));
        ok = path_text != NULL && hit_push(m, h, path_text, line, arena_text(m, bytes + start, end - start));
      }
      start = end + 1u;
      line++;
    }
  }
  free(bytes);
  return ok;
}

/* search (S6 row 8, O14 (a)): each line that holds TEXT, in each regular
   file under ROOT (walked as find; a link to a file is skipped), or in
   the file ROOT. Sorted by the path, then the line number (Q10 (a)). Each
   match is {"path", "line", "text"}. */
static const Value *search_text(Machine *m, const IoNames *n, const IoRun *run, const Value *root_arg, const Value *needle) {
  const char *root = NULL;
  struct stat st;
  FsList l = {NULL, 0u, 0u, NULL, 0};
  HitList h = {NULL, 0u, 0u};
  const Value *list = run->jl_nil;
  const Value *response = NULL;
  int failed = 0;
  int error = 0;
  int ok = 1;
  size_t i = 0;
  if (!fs_text(m, root_arg, &root)) return NULL;
  if (needle->kind != VAL_TEXT) {
    diag_fail(m->diag, "INTERNAL", m->def, "search got a value that is not a text");
    return NULL;
  }
  if (root == NULL) return fs_fail(m, "search", NULL, "the path holds a NUL byte");
  if (needle->nat == 0u) return fs_fail(m, "search", root, "the search text is empty");
  error = fs_root_stat(root, &st);
  if (error != 0) return fs_fail(m, "search", root, strerror(error));
  if (S_ISLNK(st.st_mode)) return fs_ok(m, json_wrap(m, n->jarr, list));
  if (S_ISREG(st.st_mode))
    ok = search_file(m, &h, root, needle, &error);
  else
    response = fs_scan(m, "search", root, 1, &l, &failed);
  for (i = 0; !failed && ok && error == 0 && i < l.count; i++)
    if (l.items[i].kind == KIND_FILE) ok = search_file(m, &h, l.items[i].path, needle, &error);
  if (!failed && ok && error != 0) {
    response = fs_fail(m, "search", i == 0u ? root : l.items[i - 1u].path, strerror(error));
    failed = 1;
  }
  for (i = h.count; !failed && ok && i > 0u && list != NULL; i--) {
    const Hit *hit = &h.items[i - 1u];
    const Value *fields = json_field(m, n, run->key[KEY_PATH], json_str(m, n, hit->path),
      json_field(m, n, run->key[KEY_LINE], json_num(m, n, hit->line), json_field(m, n, run->key[KEY_TEXT], json_str(m, n, hit->text), run->jf_nil)));
    list = json_cons(m, n, json_wrap(m, n->jobj, fields), list);
  }
  fs_free(&l);
  free(h.items);
  if (!ok) return NULL;
  return failed ? response : fs_ok(m, json_wrap(m, n->jarr, list));
}

/* diskUsage (S6 row 10, O16 (a)): statvfs of the filesystem that holds
   PATH, {"total", "free", "available"} in bytes (as df). */
static const Value *disk_usage(Machine *m, const IoNames *n, const IoRun *run, const Value *arg) {
  const char *path = NULL;
  struct statvfs s;
  uint64_t total = 0;
  uint64_t spare = 0;
  uint64_t avail = 0;
  const Value *fields = NULL;
  if (!fs_text(m, arg, &path)) return NULL;
  if (path == NULL) return fs_fail(m, "diskUsage", NULL, "the path holds a NUL byte");
  if (statvfs(path, &s) != 0) return fs_fail(m, "diskUsage", path, strerror(errno));
  /* macOS fsblkcnt_t is 4 bytes: the products are in uint64_t. */
  total = (uint64_t)s.f_blocks * (uint64_t)s.f_frsize;
  spare = (uint64_t)s.f_bfree * (uint64_t)s.f_frsize;
  avail = (uint64_t)s.f_bavail * (uint64_t)s.f_frsize;
  fields = json_field(m, n, run->key[KEY_TOTAL], json_num(m, n, total),
    json_field(m, n, run->key[KEY_FREE], json_num(m, n, spare), json_field(m, n, run->key[KEY_AVAILABLE], json_num(m, n, avail), run->jf_nil)));
  return fs_ok(m, json_wrap(m, n->jobj, fields));
}

/* inr unit: the value of a write operation (S6 Q2 (a)). */
static const Value *fs_unit(Machine *m) {
  return fs_ok(m, val_make(m, OP_UNIT_VAL, 0, 0, NULL, NULL, NULL));
}

/* The first failure of a copy, a remove or a trash: the PATH (malloc'd)
   and the errno ERROR, or the fixed DETAIL (S6 Q12 (a)). */
typedef struct {
  char *path;
  int error;
  const char *detail;
} FsFault;

/* Keeps the first failure. Gives 0. */
static int fs_fault(FsFault *f, const char *path, int error, const char *detail) {
  if (f->path != NULL || f->error != 0 || f->detail != NULL) return 0;
  f->path = strdup(path);
  f->error = f->path == NULL ? ENOMEM : error;
  f->detail = f->path == NULL ? NULL : detail;
  return 0;
}

static const Value *fs_fault_value(Machine *m, const char *name, FsFault *f) {
  const Value *v = fs_fail(m, name, f->path, f->detail != NULL ? f->detail : strerror(f->error));
  free(f->path);
  return v;
}

/* DIR, a `/`, then NAME (malloc'd). */
static char *fs_join(const char *dir, const char *name) {
  size_t a = strlen(dir);
  size_t b = strlen(name);
  char *out = malloc(a + b + 2u);
  if (out == NULL) return NULL;
  memcpy(out, dir, a);
  out[a] = '/';
  memcpy(out + a + 1u, name, b + 1u);
  return out;
}

/* Writes LEN bytes to FD. Gives 0, or the errno. */
static int fs_write_all(int fd, const char *bytes, size_t len) {
  size_t done = 0;
  while (done < len) {
    ssize_t put = write(fd, bytes + done, len - done);
    if (put < 0 && errno != EINTR) return errno;
    if (put > 0) done += (size_t)put;
  }
  return 0;
}

/* makeDir (S6 row 3, Q3 (a)): mkdir of each prefix, as mkdir -p. At
   EEXIST it goes on only when stat gives a directory (a link to a
   directory is a directory, Q11 (a)). A file at a parent gives ENOTDIR,
   a file at the path EEXIST. The error names the path as given. */
static const Value *make_dir(Machine *m, const Value *arg) {
  const char *path = NULL;
  char *buf = NULL;
  size_t len = 0;
  int error = 0;
  if (!fs_text(m, arg, &path)) return NULL;
  if (path == NULL) return fs_fail(m, "makeDir", NULL, "the path holds a NUL byte");
  len = strlen(path);
  buf = strdup(path);
  error = buf == NULL ? ENOMEM : len == 0u ? ENOENT : 0;
  for (size_t i = 1u; error == 0 && i <= len; i++) {
    struct stat st;
    if (i < len && (buf[i] != '/' || buf[i - 1u] == '/')) continue;
    buf[i] = '\0';
    error = mkdir(buf, 0777) == 0 ? 0 : errno;
    if (error == EEXIST) error = stat(buf, &st) != 0 ? errno : S_ISDIR(st.st_mode) ? 0 : i < len ? ENOTDIR : EEXIST;
    buf[i] = path[i];
  }
  free(buf);
  return error == 0 ? fs_unit(m) : fs_fail(m, "makeDir", path, strerror(error));
}

static int fs_copy(FsFault *f, const char *from, const char *to);

/* A file: create TO with O_EXCL, copy the bytes, then fchmod to the mode
   of FROM (the umask clears bits at the create). */
static int fs_copy_file(FsFault *f, const char *from, const char *to, mode_t mode) {
  char buf[16384];
  int in = open(from, O_RDONLY);
  int out = in < 0 ? -1 : open(to, O_WRONLY | O_CREAT | O_EXCL, 0600);
  int ok = in >= 0 && out >= 0;
  if (in < 0) fs_fault(f, from, errno, NULL);
  if (in >= 0 && out < 0) fs_fault(f, to, errno, NULL);
  while (ok) {
    ssize_t got = read(in, buf, sizeof buf);
    int error = got < 0 ? errno : fs_write_all(out, buf, (size_t)got);
    if (got == 0) break;
    if (got < 0 && error == EINTR) continue;
    if (error != 0) ok = fs_fault(f, got < 0 ? from : to, error, NULL);
  }
  ok = ok && (fchmod(out, mode & 07777) == 0 || fs_fault(f, to, errno, NULL));
  if (in >= 0) close(in);
  if (out >= 0 && close(out) != 0) ok = ok && fs_fault(f, to, errno, NULL);
  return ok;
}

/* A directory: mkdir, the entries, then chmod at the end (a read only
   directory can then get its entries). */
static int fs_copy_dir(FsFault *f, const char *from, const char *to, mode_t mode) {
  DIR *d = NULL;
  struct dirent *e = NULL;
  int ok = mkdir(to, 0700) == 0 || fs_fault(f, to, errno, NULL);
  /* The temporary directory must stay usable even under umask 0777. */
  if (ok && chmod(to, 0700) != 0) ok = fs_fault(f, to, errno, NULL);
  d = ok ? opendir(from) : NULL;
  if (ok && d == NULL) ok = fs_fault(f, from, errno, NULL);
  while (ok && (errno = 0, e = readdir(d)) != NULL) {
    char *a = NULL;
    char *b = NULL;
    if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0) continue;
    a = fs_join(from, e->d_name);
    b = fs_join(to, e->d_name);
    ok = a != NULL && b != NULL ? fs_copy(f, a, b) : fs_fault(f, from, ENOMEM, NULL);
    free(a);
    free(b);
  }
  if (ok && errno != 0) ok = fs_fault(f, from, errno, NULL);
  if (d != NULL) closedir(d);
  return ok && (chmod(to, mode & 07777) == 0 || fs_fault(f, to, errno, NULL));
}

/* A link: readlink, then symlink (a link is copied as a link, Q11 (a)). */
static int fs_copy_link(FsFault *f, const char *from, const char *to, mode_t mode) {
  char target[4096];
  ssize_t len = readlink(from, target, sizeof target);
  if (len < 0) return fs_fault(f, from, errno, NULL);
  if ((size_t)len == sizeof target) return fs_fault(f, from, ENAMETOOLONG, NULL);
  target[len] = '\0';
  if (symlink(target, to) != 0) return fs_fault(f, to, errno, NULL);
#ifdef __APPLE__
  /* macOS applies umask to links and checks their read permission. */
  return fchmodat(AT_FDCWD, to, mode & 07777, AT_SYMLINK_NOFOLLOW) == 0 || fs_fault(f, to, errno, NULL);
#else
  (void)mode;
  return 1;
#endif
}

static int fs_copy(FsFault *f, const char *from, const char *to) {
  struct stat st;
  if (lstat(from, &st) != 0) return fs_fault(f, from, errno, NULL);
  if (S_ISREG(st.st_mode)) return fs_copy_file(f, from, to, st.st_mode);
  if (S_ISDIR(st.st_mode)) return fs_copy_dir(f, from, to, st.st_mode);
  if (S_ISLNK(st.st_mode)) return fs_copy_link(f, from, to, st.st_mode);
  return fs_fault(f, from, 0, "copy cannot copy this kind (not a file, a directory or a link)");
}

/* 1 when TO is in the tree of the directory FROM: the real path of the
   parent of TO (with no last slash) is the real path of FROM or under it. */
static int fs_inside(const char *from, const char *to) {
  size_t len = strlen(to);
  char *last = NULL;
  char *parent = NULL;
  char *a = realpath(from, NULL);
  char *b = NULL;
  size_t n = a == NULL ? 0u : strlen(a);
  int inside = 0;
  while (len > 1u && to[len - 1u] == '/') len--;
  parent = strndup(to, len);
  last = parent == NULL ? NULL : strrchr(parent, '/');
  if (last != NULL && last == parent) last[1] = '\0';
  else if (last != NULL) *last = '\0';
  b = parent == NULL ? NULL : realpath(last == NULL ? "." : parent, NULL);
  inside = a != NULL && b != NULL && strncmp(a, b, n) == 0 && (b[n] == '\0' || b[n] == '/' || n == 1u);
  free(parent);
  free(a);
  free(b);
  return inside;
}

/* The copy of FROM to TO. A directory refuses a TO in its own tree. */
static int fs_copy_top(FsFault *f, const char *from, const char *to) {
  struct stat st;
  if (lstat(from, &st) != 0) return fs_fault(f, from, errno, NULL);
  if (S_ISDIR(st.st_mode) && fs_inside(from, to)) return fs_fault(f, to, 0, "the destination is in the source tree");
  return fs_copy(f, from, to);
}

/* Removes the tree PATH (the EXDEV leg of move): a directory after its
   entries. A link is removed, not followed. */
static int fs_remove(FsFault *f, const char *path) {
  struct stat st;
  DIR *d = NULL;
  struct dirent *e = NULL;
  int ok = lstat(path, &st) == 0 || fs_fault(f, path, errno, NULL);
  if (ok && !S_ISDIR(st.st_mode)) return unlink(path) == 0 || fs_fault(f, path, errno, NULL);
  d = ok ? opendir(path) : NULL;
  if (ok && d == NULL) ok = fs_fault(f, path, errno, NULL);
  while (ok && (errno = 0, e = readdir(d)) != NULL) {
    char *a = NULL;
    if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0) continue;
    a = fs_join(path, e->d_name);
    ok = a != NULL ? fs_remove(f, a) : fs_fault(f, path, ENOMEM, NULL);
    free(a);
  }
  if (ok && errno != 0) ok = fs_fault(f, path, errno, NULL);
  if (d != NULL) closedir(d);
  return ok && (rmdir(path) == 0 || fs_fault(f, path, errno, NULL));
}

/* The two path arguments of move and copy. Gives 0 after a diagnostic;
   *FROM or *TO is NULL when its text holds a NUL byte. */
static int fs_two_paths(Machine *m, const Value *a, const Value *b, const char **from, const char **to) {
  return fs_text(m, a, from) && fs_text(m, b, to);
}

/* 1 when TO is there (lstat). Else 0 with *ERROR the errno, 0 for ENOENT. */
static int fs_there(const char *to, int *error) {
  struct stat st;
  int there = lstat(to, &st) == 0;
  *error = there || errno == ENOENT ? 0 : errno;
  return there;
}

/* move (S6 row 5, Q3 (a) and Q4 (a)). rename replaces a file and an empty
   directory with no error, thus lstat (TO) first. Another process can
   make TO between the lstat and the rename: a race window. At EXDEV (or
   FORCE_EXDEV): copy with the mode bits, then remove the source tree.
   When the copy fails, the source stays. */
static const Value *move_path(Machine *m, const IoRun *run, const Value *from_arg, const Value *to_arg) {
  const char *from = NULL;
  const char *to = NULL;
  FsFault f = {NULL, 0, NULL};
  int error = 0;
  if (!fs_two_paths(m, from_arg, to_arg, &from, &to)) return NULL;
  if (from == NULL || to == NULL) return fs_fail(m, "move", NULL, "the path holds a NUL byte");
  if (fs_there(to, &error)) return fs_fail(m, "move", to, strerror(EEXIST));
  if (error != 0) return fs_fail(m, "move", to, strerror(error));
  error = run->env->force_exdev ? EXDEV : rename(from, to) == 0 ? 0 : errno;
  if (error == 0) return fs_unit(m);
  if (error != EXDEV) return fs_fail(m, "move", from, strerror(error));
  return fs_copy_top(&f, from, to) && fs_remove(&f, from) ? fs_unit(m) : fs_fault_value(m, "move", &f);
}

/* copy (S6 row 7, Q3 (a)): refuse a TO that is there (the race window of
   move), then copy the tree with the mode bits. */
static const Value *copy_path(Machine *m, const Value *from_arg, const Value *to_arg) {
  const char *from = NULL;
  const char *to = NULL;
  FsFault f = {NULL, 0, NULL};
  int error = 0;
  if (!fs_two_paths(m, from_arg, to_arg, &from, &to)) return NULL;
  if (from == NULL || to == NULL) return fs_fail(m, "copy", NULL, "the path holds a NUL byte");
  if (fs_there(to, &error)) return fs_fail(m, "copy", to, strerror(EEXIST));
  if (error != 0) return fs_fail(m, "copy", to, strerror(error));
  return fs_copy_top(&f, from, to) ? fs_unit(m) : fs_fault_value(m, "copy", &f);
}

/* jnum (inl N) of the signed N: an mtime before the epoch stays. */
static const Value *json_int(Machine *m, const IoNames *n, int64_t value) {
  const Value *num = val_int64(m, value);
  const Value *sum = num == NULL ? NULL : val_make(m, OP_INL, 0, 1, num, NULL, NULL);
  return sum == NULL ? NULL : val_ctor(m, n->jnum, &sum, 1u);
}

/* stat (S9 row 14, O-S9-5 (a)): lstat of PATH, thus a link gives the kind
   link. {"kind", "size", "mtime"}: the Q16 kind, st_size in bytes and
   st_mtime in seconds after the epoch. */
static const Value *stat_path(Machine *m, const IoNames *n, const IoRun *run, const Value *arg) {
  const char *path = NULL;
  const Value *fields = NULL;
  struct stat st;
  if (!fs_text(m, arg, &path)) return NULL;
  if (path == NULL) return fs_fail(m, "stat", NULL, "the path holds a NUL byte");
  if (lstat(path, &st) != 0) return fs_fail(m, "stat", path, strerror(errno));
  fields = json_field(m, n, run->key[KEY_MTIME], json_int(m, n, (int64_t)st.st_mtime), run->jf_nil);
  fields = json_field(m, n, run->key[KEY_SIZE], json_num(m, n, (uint64_t)st.st_size), fields);
  fields = json_field(m, n, run->key[KEY_KIND], run->kind[kind_of(st.st_mode)], fields);
  return fs_ok(m, json_wrap(m, n->jobj, fields));
}

/* 1 when no component of REST is empty, `.` or `..`. */
static int fs_plain_rest(const char *rest) {
  const char *c = rest;
  int plain = 1;
  while (plain && *c != '\0') {
    size_t len = strcspn(c, "/");
    int dots = (len == 1u && c[0] == '.') || (len == 2u && c[0] == '.' && c[1] == '.');
    plain = len != 0u && !dots && !(c[len] == '/' && c[len + 1u] == '\0');
    c += c[len] == '/' ? len + 1u : len;
  }
  return plain;
}

/* realPath (S9 row 15): realpath(3) of the longest leading part of PATH
   that is there, then the other components as given. A `.`, `..` or
   empty component in that rest gives inl. CUT is the start of the rest:
   while the leading part is not there (ENOENT), it goes back one
   component. */
static const Value *real_path(Machine *m, const Value *arg) {
  const char *path = NULL;
  const char *rest = NULL;
  char *resolved = NULL;
  char *out = NULL;
  size_t cut = 0;
  size_t len = 0;
  size_t sep = 0;
  int error = 0;
  int more = 1;
  if (!fs_text(m, arg, &path)) return NULL;
  if (path == NULL) return fs_fail(m, "realPath", NULL, "the path holds a NUL byte");
  if (path[0] == '\0') return fs_fail(m, "realPath", path, strerror(ENOENT));
  cut = strlen(path);
  while (more) {
    size_t end = cut;
    char *head = NULL;
    while (end > 1u && path[end - 1u] == '/') end--;
    head = end == 0u ? strdup(".") : strndup(path, end);
    resolved = head == NULL ? NULL : realpath(head, NULL);
    error = head == NULL ? ENOMEM : resolved == NULL ? errno : 0;
    free(head);
    more = error == ENOENT && end > 0u && !(end == 1u && path[0] == '/');
    while (more && end > 0u && path[end - 1u] != '/') end--;
    cut = more ? end : cut;
  }
  if (resolved == NULL) return fs_fail(m, "realPath", path, strerror(error));
  rest = path + cut;
  if (!fs_plain_rest(rest)) {
    free(resolved);
    return fs_fail(m, "realPath", path, "a component after the leading part is empty, . or ..");
  }
  len = strlen(resolved);
  sep = rest[0] != '\0' && resolved[len - 1u] != '/' ? 1u : 0u;
  out = arena_alloc(m->arena, len + sep + strlen(rest) + 1u);
  if (out != NULL) {
    memcpy(out, resolved, len);
    memcpy(out + len, "/", sep);
    memcpy(out + len + sep, rest, strlen(rest) + 1u);
  }
  free(resolved);
  if (out == NULL) {
    diag_fail(m->diag, "OOM", m->def, "no memory for the real path of %s", path);
    return NULL;
  }
  return fs_ok(m, val_text(m, out, strlen(out)));
}

/* now (S9 row 16): CLOCK_REALTIME in seconds after the epoch. */
static const Value *now_seconds(Machine *m) {
  struct timespec ts;
  if (clock_gettime(CLOCK_REALTIME, &ts) != 0) {
    diag_fail(m->diag, "IO_CLOCK", m->def, "clock_gettime: %s", strerror(errno));
    return NULL;
  }
  return val_int64(m, (int64_t)ts.tv_sec);
}

#define READ_MAX_BYTES ((int64_t)16 << 20)

/* readFileMax (S9 row 17): open with O_NOFOLLOW, then at most N bytes. An
   N that is not from 0 to 16 MiB gives inl, a directory EISDIR. */
static const Value *read_file_max(Machine *m, const Value *arg, const Value *count) {
  const char *path = NULL;
  const Value *text = NULL;
  struct stat st;
  char *buf = NULL;
  size_t want = 0;
  size_t used = 0;
  ssize_t got = 1;
  int fd = -1;
  int error = 0;
  if (!fs_text(m, arg, &path)) return NULL;
  if (count->kind != VAL_INT64) {
    diag_fail(m->diag, "INTERNAL", m->def, "readFileMax got a count that is not an Int64");
    return NULL;
  }
  if (path == NULL) return fs_fail(m, "readFileMax", NULL, "the path holds a NUL byte");
  if (count->i64 < 0 || count->i64 > READ_MAX_BYTES) return fs_fail(m, "readFileMax", path, "the byte count is not from 0 to 16777216");
  want = (size_t)count->i64;
  fd = open(path, O_RDONLY | O_NOFOLLOW);
  if (fd < 0) return fs_fail(m, "readFileMax", path, strerror(errno));
  error = fstat(fd, &st) != 0 ? errno : S_ISDIR(st.st_mode) ? EISDIR : 0;
  buf = error == 0 ? malloc(want + 1u) : NULL;
  if (error == 0 && buf == NULL) error = ENOMEM;
  while (error == 0 && got > 0 && used < want) {
    got = read(fd, buf + used, want - used);
    error = got < 0 && errno != EINTR ? errno : 0;
    used += got > 0 ? (size_t)got : 0u;
    got = got < 0 ? 1 : got;
  }
  close(fd);
  text = error == 0 ? arena_text(m, buf, used) : NULL;
  free(buf);
  return error != 0 ? fs_fail(m, "readFileMax", path, strerror(error)) : fs_ok(m, text);
}

/* A rename that refuses a TO that is there, in one step: macOS
   renamex_np with RENAME_EXCL, Linux renameat2 with RENAME_NOREPLACE.
   Gives 0, or the errno. */
static int rename_excl(const char *from, const char *to) {
#ifdef __APPLE__
  return renamex_np(from, to, RENAME_EXCL) == 0 ? 0 : errno;
#else
  return renameat2(AT_FDCWD, from, AT_FDCWD, to, RENAME_NOREPLACE) == 0 ? 0 : errno;
#endif
}

/* moveExcl (S9 row 21): a move with no race window. EXDEV (or
   FORCE_EXDEV) gives inl with no copy, thus the source stays. */
static const Value *move_excl(Machine *m, const IoRun *run, const Value *from_arg, const Value *to_arg) {
  const char *from = NULL;
  const char *to = NULL;
  int error = 0;
  if (!fs_two_paths(m, from_arg, to_arg, &from, &to)) return NULL;
  if (from == NULL || to == NULL) return fs_fail(m, "moveExcl", NULL, "the path holds a NUL byte");
  error = run->env->force_exdev ? EXDEV : rename_excl(from, to);
  if (error == 0) return fs_unit(m);
  return fs_fail(m, "moveExcl", error == EEXIST ? to : from, strerror(error));
}

/* appendLog (S9 row 22, R1 (a)): one write of TEXT at the end of LOG_PATH
   (NULL: no HOME). It makes each missing directory above the file with
   mode 0700, then opens the file with O_APPEND, O_CREAT and O_NOFOLLOW,
   mode 0600. The text goes as given: the guest gives the newline. */
static const Value *append_log(Machine *m, const IoRun *run, const Value *arg) {
  const char *log = run->env->log_path;
  const Value *response = NULL;
  struct stat st;
  char *dir = NULL;
  char *slash = NULL;
  int fd = -1;
  int error = 0;
  if (arg->kind != VAL_TEXT) {
    diag_fail(m->diag, "INTERNAL", m->def, "appendLog got a value that is not a text");
    return NULL;
  }
  if (log == NULL) return fs_fail(m, "appendLog", NULL, "HOME is not set");
  dir = strdup(log);
  if (dir == NULL) return fs_fail(m, "appendLog", log, strerror(ENOMEM));
  slash = dir[0] == '\0' ? NULL : strchr(dir + 1, '/');
  while (error == 0 && slash != NULL) {
    *slash = '\0';
    error = lstat(dir, &st) == 0 ? 0 : errno != ENOENT ? errno : mkdir(dir, 0700) == 0 ? 0 : errno;
    if (error == 0) {
      *slash = '/';
      slash = strchr(slash + 1, '/');
    }
  }
  response = error != 0 ? fs_fail(m, "appendLog", dir, strerror(error)) : NULL;
  free(dir);
  if (error != 0) return response;
  fd = open(log, O_WRONLY | O_APPEND | O_CREAT | O_NOFOLLOW, 0600);
  if (fd < 0) return fs_fail(m, "appendLog", log, strerror(errno));
  error = fs_write_all(fd, arg->name, (size_t)arg->nat);
  error = close(fd) != 0 && error == 0 ? errno : error;
  return error != 0 ? fs_fail(m, "appendLog", log, strerror(error)) : fs_unit(m);
}

#define CONFIRM_LINE 256u

/* confirm (S9 row 23, R2 (a)): writes PROMPT to the terminal (TTY_FD, or
   /dev/tty with O_RDWR and O_NOCTTY when TTY_FD is -1), then reads one
   line of at most 256 bytes. Only `y` or `yes` with the newline removed
   (the exact bytes) gives true. Each other case gives false. An overlong
   line is drained so its tail cannot answer the next confirmation. */
static const Value *confirm_tty(Machine *m, const IoRun *run, const Value *prompt) {
  char line[CONFIRM_LINE];
  size_t used = 0;
  ssize_t got = 1;
  int fd = -1;
  int yes = 0;
  if (prompt->kind != VAL_TEXT) {
    diag_fail(m->diag, "INTERNAL", m->def, "confirm got a value that is not a text");
    return NULL;
  }
  fd = run->env->tty_fd >= 0 ? run->env->tty_fd : open("/dev/tty", O_RDWR | O_NOCTTY);
  if (fd >= 0 && fs_write_all(fd, prompt->name, (size_t)prompt->nat) == 0) {
    while (got > 0 && used < CONFIRM_LINE && (used == 0u || line[used - 1u] != '\n')) {
      got = read(fd, line + used, 1u);
      used += got > 0 ? 1u : 0u;
      got = got < 0 && errno == EINTR ? 1 : got;
    }
    if (used == CONFIRM_LINE && line[used - 1u] != '\n') {
      char rest = '\0';
      while (got > 0 && rest != '\n') {
        got = read(fd, &rest, 1u);
        got = got < 0 && errno == EINTR ? 1 : got;
      }
    }
    used -= used > 0u && line[used - 1u] == '\n' ? 1u : 0u;
    yes = (used == 1u && memcmp(line, "y", 1u) == 0) || (used == 3u && memcmp(line, "yes", 3u) == 0);
  }
  if (fd >= 0 && fd != run->env->tty_fd) close(fd);
  return val_nat(m, yes ? 1u : 0u);
}

/* getEnv (S9 row 24, O-S9-1 (a)): getenv(3). none when NAME is not set or
   holds a NUL byte. */
static const Value *get_env(Machine *m, const Value *arg) {
  const char *name = NULL;
  const char *value = NULL;
  const Value *text = NULL;
  if (!fs_text(m, arg, &name)) return NULL;
  value = name == NULL ? NULL : getenv(name);
  if (value == NULL) return val_make(m, OP_NONE, 0, 0, NULL, NULL, NULL);
  text = arena_text(m, value, strlen(value));
  return text == NULL ? NULL : val_make(m, OP_SOME, 0, 1, text, NULL, NULL);
}

/* The walk options of findMax, searchMax and treeSize (PLAN 10.4): one
   JSON object, and a missing key takes its default. The defaults and the
   ceilings are O-S9-3 (a). minSize and minMtime are findMax keys only. */
typedef enum { OPT_MAX_DEPTH, OPT_MAX_HITS, OPT_MAX_FILES, OPT_MAX_FILE_BYTES, OPT_MIN_SIZE, OPT_MIN_MTIME, OPT_SKIP_PATHS, OPT_SKIP_NAMES, OPT_COUNT } Opt;

static const char *const opt_names[OPT_COUNT] = {"maxDepth", "maxHits", "maxFiles", "maxFileBytes", "minSize", "minMtime", "skipPaths", "skipNames"};
static const int64_t opt_defaults[OPT_SKIP_PATHS] = {8, 50, 20000, 1048576, 0, 0};
static const int64_t opt_ceilings[OPT_SKIP_PATHS] = {64, 1000, 200000, 16777216, INT64_MAX, INT64_MAX};

/* The number options, and the texts of skipPaths (0) and skipNames (1). */
typedef struct {
  int64_t num[OPT_SKIP_PATHS];
  const char **items[2];
  size_t count[2];
} WalkOpts;

/* The option of the Text KEY, or OPT_COUNT when KEY is not an option of
   the operation (MIN: minSize and minMtime are options). */
static Opt walk_opt(const Value *key, int min) {
  int i = 0;
  while (i < OPT_COUNT && !(key->kind == VAL_TEXT && key->nat == strlen(opt_names[i]) && memcmp(key->name, opt_names[i], (size_t)key->nat) == 0)) i++;
  return i == OPT_MIN_SIZE || i == OPT_MIN_MTIME ? (min ? (Opt)i : OPT_COUNT) : (Opt)i;
}

/* Reads the number option K from V into O, or writes the detail of a bad
   value into DETAIL. */
static void walk_num(const IoNames *n, Opt k, const Value *v, WalkOpts *o, char *detail, size_t cap) {
  const Value *sum = val_is(v, OP_CTOR) && v->inst == n->jnum ? v->args[0] : NULL;
  const Value *num = sum != NULL && val_is(sum, OP_INL) ? sum->args[0] : NULL;
  char above[40];
  const char *bad = NULL;
  snprintf(above, sizeof above, "is above %lld", (long long)opt_ceilings[k]);
  bad = num == NULL || num->kind != VAL_INT64 ? "is not an integer" : num->i64 < 0 ? "is negative" : num->i64 > opt_ceilings[k] ? above : NULL;
  if (bad != NULL)
    snprintf(detail, cap, "the walk option %s %s", opt_names[k], bad);
  else
    o->num[k] = num->i64;
}

/* Reads the list option K (skipPaths or skipNames) from V into O: each
   item is a text with no NUL byte, and each skipPaths item starts with
   `/`. Writes the detail of a bad value into DETAIL. Gives 0 after an
   OOM diagnostic. */
static int walk_list(Machine *m, const IoNames *n, Opt k, const Value *v, WalkOpts *o, char *detail, size_t cap) {
  const Value *l = val_is(v, OP_CTOR) && v->inst == n->jarr ? v->args[0] : NULL;
  const Value *c = l;
  int at = k == OPT_SKIP_NAMES;
  const char *want = at ? "texts" : "absolute paths";
  size_t count = 0;
  const char **items = NULL;
  for (; c != NULL && val_is(c, OP_CTOR) && c->inst == n->jl_cons; c = c->args[1]) count++;
  items = count == 0u ? NULL : arena_alloc(m->arena, count * sizeof *items);
  if (count > 0u && items == NULL) return diag_fail(m->diag, "OOM", m->def, "no memory for %zu walk option texts", count);
  o->items[at] = items;
  o->count[at] = 0u;
  if (l == NULL) snprintf(detail, cap, "the walk option %s is not a list of %s", opt_names[k], want);
  for (c = l; c != NULL && detail[0] == '\0' && o->count[at] < count; c = c->args[1]) {
    const Value *s = c->args[0];
    const char *text = NULL;
    if (val_is(s, OP_CTOR) && s->inst == n->jstr && !fs_text(m, s->args[0], &text)) return 0;
    if (text != NULL && (at || text[0] == '/')) {
      char *resolved = at ? NULL : realpath(text, NULL);
      const char *item = resolved == NULL ? text : arena_strndup(m->arena, resolved, strlen(resolved));
      free(resolved);
      if (item == NULL) return diag_fail(m->diag, "OOM", m->def, "no memory for a walk option path");
      items[o->count[at]++] = item;
    } else
      snprintf(detail, cap, "the walk option %s is not a list of %s", opt_names[k], want);
  }
  return 1;
}

/* Reads the walk options V of OP at ROOT into O. Gives 1, or 0 with *FAIL
   the inl response (NULL after an OOM diagnostic). MIN: minSize and
   minMtime are options. A key that is given twice gives inl. */
static int walk_opts(Machine *m, const IoNames *n, const char *op, const char *root, const Value *v, int min, WalkOpts *o, const Value **fail) {
  const Value *f = val_is(v, OP_CTOR) && v->inst == n->jobj ? v->args[0] : NULL;
  char detail[160];
  unsigned seen = 0u;
  int ok = 1;
  memcpy(o->num, opt_defaults, sizeof o->num);
  o->items[0] = o->items[1] = NULL;
  o->count[0] = o->count[1] = 0u;
  detail[0] = '\0';
  if (f == NULL) snprintf(detail, sizeof detail, "the walk options are not an object");
  for (; ok && detail[0] == '\0' && f != NULL && val_is(f, OP_CTOR) && f->inst == n->jf_cons; f = f->args[2]) {
    const Value *key = f->args[0];
    Opt k = walk_opt(key, min);
    int twice = k != OPT_COUNT && ((seen >> k) & 1u) != 0u;
    int len = key->kind == VAL_TEXT && key->nat < 64u ? (int)key->nat : 64;
    if (k == OPT_COUNT || twice)
      snprintf(detail, sizeof detail, "the walk option %.*s is %s", len, key->kind == VAL_TEXT ? key->name : "", twice ? "given twice" : "not known");
    if (detail[0] == '\0' && k < OPT_SKIP_PATHS) walk_num(n, k, f->args[1], o, detail, sizeof detail);
    if (detail[0] == '\0' && k >= OPT_SKIP_PATHS && k < OPT_COUNT) ok = walk_list(m, n, k, f->args[1], o, detail, sizeof detail);
    seen |= k != OPT_COUNT ? 1u << k : 0u;
  }
  *fail = ok && detail[0] != '\0' ? fs_fail(m, op, root, detail) : NULL;
  return ok && detail[0] == '\0';
}

/* An entry of a capped walk: the path (malloc'd), the offset of its base
   name, its kind and level (1: an entry of the root), its lstat size and
   mtime, and for treeSize the bytes (st_blocks times 512, itself in, as
   du) and the count of the entries under it. */
typedef struct {
  char *path;
  size_t base;
  Kind kind;
  uint64_t level;
  int64_t size;
  int64_t mtime;
  uint64_t bytes;
  uint64_t files;
} WalkItem;

/* A capped walk: the items, the count of the entries that it looked at,
   CUT when maxFiles stopped it, and the first error (as FsList). SIZES:
   treeSize (each level is entered, only on the device DEV of the root). */
typedef struct {
  const WalkOpts *o;
  WalkItem *items;
  size_t count;
  size_t cap;
  uint64_t files;
  int cut;
  int sizes;
  dev_t dev;
  char *failed;
  int error;
} Walk;

/* A treeSize folder of the result. */
typedef struct {
  const char *path;
  uint64_t bytes;
  uint64_t files;
} WalkDir;

static void walk_free(Walk *w) {
  for (size_t i = 0; i < w->count; i++) free(w->items[i].path);
  free(w->items);
  free(w->failed);
}

/* Records the first error, errno ERROR at PATH. Gives 0. */
static int walk_error(Walk *w, const char *path, int error) {
  if (w->error == 0) {
    w->failed = strdup(path);
    w->error = error;
  }
  return 0;
}

/* 1 when a skipNames glob matches the base name NAME (fnmatch flags 0). */
static int walk_name_skipped(const WalkOpts *o, const char *name) {
  size_t i = 0;
  while (i < o->count[1] && fnmatch(o->items[1][i], name, 0) != 0) i++;
  return i < o->count[1];
}

/* 1 when PATH names a skipPaths folder. Resolve both spellings so that
   relative roots, trailing slashes and aliases use the same comparison.
   Keep literal matching when realpath cannot resolve the path. */
static int walk_path_skipped(const WalkOpts *o, const char *path) {
  char *resolved = o->count[0] == 0u ? NULL : realpath(path, NULL);
  const char *full = resolved == NULL ? path : resolved;
  size_t len = strlen(full);
  int skipped = 0;
  for (size_t i = 0; !skipped && i < o->count[0]; i++) {
    size_t s = strlen(o->items[0][i]);
    while (s > 1u && o->items[0][i][s - 1u] == '/') s--;
    skipped = s == len && memcmp(o->items[0][i], full, s) == 0;
  }
  free(resolved);
  return skipped;
}

/* 1 when COUNT hits are more than maxHits: then cut is true. */
static int walk_cap(size_t count, const WalkOpts *o) {
  return count > (size_t)o->num[OPT_MAX_HITS];
}

static int walk_dir(Walk *w, const char *dir, uint64_t level, uint64_t *bytes, uint64_t *files);

/* Adds DIR/NAME at LEVEL to W from lstat (S6 Q11 (a): no link is
   followed). A skipNames match is not listed. A directory is entered when
   it is not a skipPaths folder and LEVEL is less than maxDepth (treeSize:
   each level, on the device of the root). Adds the bytes and the entries
   to *BYTES and *FILES. Gives 0 at an error or at the maxFiles cut. */
static int walk_entry(Walk *w, const char *dir, const char *name, uint64_t level, uint64_t *bytes, uint64_t *files) {
  size_t a = strlen(dir);
  size_t b = strlen(name);
  size_t at = w->count;
  char *path = NULL;
  struct stat st;
  uint64_t sub_bytes = 0;
  uint64_t sub_files = 0;
  int same = 1;
  int ok = 1;
  if (walk_name_skipped(w->o, name)) return 1;
  w->cut = w->files == (uint64_t)w->o->num[OPT_MAX_FILES];
  if (w->cut) return 0;
  path = malloc(a + b + 2u);
  if (path == NULL) return walk_error(w, dir, ENOMEM);
  memcpy(path, dir, a);
  path[a] = '/';
  memcpy(path + a + 1u, name, b + 1u);
  if (lstat(path, &st) != 0) {
    walk_error(w, path, errno);
    free(path);
    return 0;
  }
  if (w->count == w->cap) {
    size_t cap = w->cap == 0u ? 64u : w->cap * 2u;
    WalkItem *items = cap < w->cap ? NULL : realloc(w->items, cap * sizeof *items);
    if (items == NULL) {
      walk_error(w, path, ENOMEM);
      free(path);
      return 0;
    }
    w->items = items;
    w->cap = cap;
  }
  w->items[at].path = path;
  w->items[at].base = a + 1u;
  w->items[at].kind = kind_of(st.st_mode);
  w->items[at].level = level;
  w->items[at].size = (int64_t)st.st_size;
  w->items[at].mtime = (int64_t)st.st_mtime;
  w->count++;
  w->files++;
  same = !w->sizes || st.st_dev == w->dev;
  sub_bytes = same ? (uint64_t)st.st_blocks * 512u : 0u;
  if (S_ISDIR(st.st_mode) && same && !walk_path_skipped(w->o, path) && (w->sizes || level < (uint64_t)w->o->num[OPT_MAX_DEPTH]))
    ok = walk_dir(w, path, level, &sub_bytes, &sub_files);
  w->items[at].bytes = sub_bytes;
  w->items[at].files = sub_files;
  *bytes += sub_bytes;
  *files += sub_files + 1u;
  return ok;
}

/* Adds each entry of the directory DIR at LEVEL, without . and .., to W
   at LEVEL + 1. A folder under the root that opendir refuses (EACCES or
   EPERM, for example macOS TCC in HOME) is not entered (O-S9-8 (a)). */
static int walk_dir(Walk *w, const char *dir, uint64_t level, uint64_t *bytes, uint64_t *files) {
  DIR *d = opendir(dir);
  struct dirent *e = NULL;
  int ok = 1;
  int error = d == NULL ? errno : 0;
  if (d == NULL) return level > 0u && (error == EACCES || error == EPERM) ? 1 : walk_error(w, dir, error);
  while (ok && (errno = 0, e = readdir(d)) != NULL)
    if (strcmp(e->d_name, ".") != 0 && strcmp(e->d_name, "..") != 0) ok = walk_entry(w, dir, e->d_name, level + 1u, bytes, files);
  if (ok && errno != 0) ok = walk_error(w, dir, errno);
  closedir(d);
  return ok;
}

/* Byte order of the paths (S6 Q10 (a)). */
static int walk_order(const void *a, const void *b) {
  return strcmp(((const WalkItem *)a)->path, ((const WalkItem *)b)->path);
}

/* The largest bytes first, then byte order of the paths. */
static int walk_size_order(const void *a, const void *b) {
  const WalkDir *x = a;
  const WalkDir *y = b;
  return x->bytes != y->bytes ? (x->bytes < y->bytes ? 1 : -1) : strcmp(x->path, y->path);
}

/* Walks ROOT for OP into W, the items sorted by path. As find, a root that
   is not a directory gives ENOTDIR. A skipPaths root is not entered.
   *BYTES and *FILES get the totals of the root, its own bytes in. Gives
   NULL when the walk is good or cut, else the inl response (NULL after an
   OOM diagnostic: then *FAILED is 1). */
static const Value *walk_scan(Machine *m, const char *op, const char *root, Walk *w, uint64_t *bytes, uint64_t *files, int *failed) {
  struct stat st;
  int error = fs_root_stat(root, &st);
  *failed = 0;
  error = error == 0 && !S_ISDIR(st.st_mode) ? ENOTDIR : error;
  w->dev = error == 0 ? st.st_dev : 0;
  *bytes = error == 0 ? (uint64_t)st.st_blocks * 512u : 0u;
  *files = 0u;
  if (error == 0 && !walk_path_skipped(w->o, root) && (w->sizes || w->o->num[OPT_MAX_DEPTH] > 0) && !walk_dir(w, root, 0u, bytes, files))
    error = w->error;
  if (error == 0) {
    if (w->count > 1u) qsort(w->items, w->count, sizeof *w->items, walk_order);
    return NULL;
  }
  *failed = 1;
  return fs_fail(m, op, w->failed != NULL ? w->failed : root, strerror(error));
}

/* 1 when the item E is a findMax hit: GLOB matches its base name (as
   find), and its size and mtime are at least minSize and minMtime. */
static int walk_hit(const WalkItem *e, const char *glob, const WalkOpts *o) {
  return fnmatch(glob, e->path + e->base, 0) == 0 && e->size >= o->num[OPT_MIN_SIZE] && e->mtime >= o->num[OPT_MIN_MTIME];
}

/* inr {KEY: [LIST], "files": N, "skipped": SKIPPED (WITH_SKIPPED only),
   "cut": B}. */
static const Value *walk_value(Machine *m, const IoNames *n, const IoRun *run, Key key, const Value *list, const Walk *w, int with_skipped, uint64_t skipped) {
  const Value *cut = json_wrap(m, n->jbool, val_nat(m, w->cut ? 1u : 0u));
  const Value *fields = json_field(m, n, run->key[KEY_CUT], cut, run->jf_nil);
  fields = with_skipped ? json_field(m, n, run->key[KEY_SKIPPED], json_num(m, n, skipped), fields) : fields;
  fields = json_field(m, n, run->key[KEY_FILES], json_num(m, n, w->files), fields);
  fields = json_field(m, n, run->key[key], json_wrap(m, n->jarr, list), fields);
  return fs_ok(m, json_wrap(m, n->jobj, fields));
}

/* findMax (S9 row 18, O-S9-2 (a), O-S9-3 (a)): the find walk with the walk
   options. Each hit is {"path", "kind", "size", "mtime"} from lstat, in
   byte order. After maxHits hits, cut is true. */
static const Value *find_max(Machine *m, const IoNames *n, const IoRun *run, const Value *root_arg, const Value *glob_arg, const Value *opt_arg) {
  const char *root = NULL;
  const char *glob = NULL;
  const Value *response = NULL;
  const Value *list = run->jl_nil;
  WalkOpts o;
  Walk w = {&o, NULL, 0u, 0u, 0u, 0, 0, 0, NULL, 0};
  uint64_t bytes = 0;
  uint64_t files = 0;
  size_t kept = 0;
  size_t end = 0;
  int full = 0;
  int failed = 0;
  if (!fs_text(m, root_arg, &root) || !fs_text(m, glob_arg, &glob)) return NULL;
  if (root == NULL) return fs_fail(m, "findMax", NULL, "the path holds a NUL byte");
  if (glob == NULL) return fs_fail(m, "findMax", root, "the glob holds a NUL byte");
  if (!walk_opts(m, n, "findMax", root, opt_arg, 1, &o, &response)) return response;
  response = walk_scan(m, "findMax", root, &w, &bytes, &files, &failed);
  for (size_t i = 0; !failed && !full && i < w.count; i++)
    if (walk_hit(&w.items[i], glob, &o)) {
      kept++;
      full = walk_cap(kept, &o);
      end = full ? end : i + 1u;
    }
  w.cut = w.cut || full;
  for (size_t i = end; !failed && i > 0u && list != NULL; i--) {
    const WalkItem *e = &w.items[i - 1u];
    const Value *fields = NULL;
    if (walk_hit(e, glob, &o)) {
      fields = json_field(m, n, run->key[KEY_MTIME], json_int(m, n, e->mtime), run->jf_nil);
      fields = json_field(m, n, run->key[KEY_SIZE], json_num(m, n, (uint64_t)e->size), fields);
      fields = json_field(m, n, run->key[KEY_KIND], run->kind[e->kind], fields);
      fields = json_field(m, n, run->key[KEY_PATH], json_str(m, n, arena_text(m, e->path, strlen(e->path))), fields);
      list = json_cons(m, n, json_wrap(m, n->jobj, fields), list);
    }
  }
  response = failed ? response : walk_value(m, n, run, KEY_HITS, list, &w, 0, 0u);
  walk_free(&w);
  return response;
}

/* The line TEXT of a searchMax hit: at most 240 bytes, cut back to the
   start of a UTF-8 character. */
static const Value *walk_line(Machine *m, const Value *text) {
  size_t len = text->nat > 240u ? 240u : (size_t)text->nat;
  while (len > 0u && len < text->nat && ((unsigned char)text->name[len] & 0xC0u) == 0x80u) len--;
  return len == text->nat ? text : arena_text(m, text->name, len);
}

/* searchMax (S9 row 19, O-S9-3 (a)): the search rules with the walk
   options. A file above maxFileBytes is not read (skipped). Each hit is
   {"path", "line", "text"}, the text at most 240 bytes. After maxHits
   hits, cut is true. */
static const Value *search_max(Machine *m, const IoNames *n, const IoRun *run, const Value *root_arg, const Value *needle, const Value *opt_arg) {
  const char *root = NULL;
  const Value *response = NULL;
  const Value *list = run->jl_nil;
  struct stat st;
  WalkOpts o;
  Walk w = {&o, NULL, 0u, 0u, 0u, 0, 0, 0, NULL, 0};
  HitList h = {NULL, 0u, 0u};
  uint64_t bytes = 0;
  uint64_t files = 0;
  uint64_t skipped = 0;
  size_t shown = 0;
  size_t i = 0;
  int failed = 0;
  int error = 0;
  int ok = 1;
  if (!fs_text(m, root_arg, &root)) return NULL;
  if (needle->kind != VAL_TEXT) {
    diag_fail(m->diag, "INTERNAL", m->def, "searchMax got a value that is not a text");
    return NULL;
  }
  if (root == NULL) return fs_fail(m, "searchMax", NULL, "the path holds a NUL byte");
  if (needle->nat == 0u) return fs_fail(m, "searchMax", root, "the search text is empty");
  if (!walk_opts(m, n, "searchMax", root, opt_arg, 0, &o, &response)) return response;
  error = fs_root_stat(root, &st);
  if (error != 0) return fs_fail(m, "searchMax", root, strerror(error));
  if (S_ISREG(st.st_mode)) {
    w.cut = o.num[OPT_MAX_FILES] == 0;
    w.files = w.cut ? 0u : 1u;
    skipped = !w.cut && (uint64_t)st.st_size > (uint64_t)o.num[OPT_MAX_FILE_BYTES] ? 1u : 0u;
    ok = w.cut || skipped == 1u || search_file(m, &h, root, needle, &error);
  }
  if (!S_ISREG(st.st_mode) && !S_ISLNK(st.st_mode)) response = walk_scan(m, "searchMax", root, &w, &bytes, &files, &failed);
  for (i = 0; !failed && ok && error == 0 && !walk_cap(h.count, &o) && i < w.count; i++) {
    const WalkItem *e = &w.items[i];
    int big = e->kind == KIND_FILE && (uint64_t)e->size > (uint64_t)o.num[OPT_MAX_FILE_BYTES];
    skipped += big ? 1u : 0u;
    if (e->kind == KIND_FILE && !big) ok = search_file(m, &h, e->path, needle, &error);
  }
  if (!failed && ok && error != 0) {
    response = fs_fail(m, "searchMax", i == 0u ? root : w.items[i - 1u].path, strerror(error));
    failed = 1;
  }
  w.cut = w.cut || walk_cap(h.count, &o);
  shown = walk_cap(h.count, &o) ? (size_t)o.num[OPT_MAX_HITS] : h.count;
  for (i = shown; !failed && ok && i > 0u && list != NULL; i--) {
    const Hit *hit = &h.items[i - 1u];
    const Value *fields = json_field(m, n, run->key[KEY_TEXT], json_str(m, n, walk_line(m, hit->text)), run->jf_nil);
    fields = json_field(m, n, run->key[KEY_LINE], json_num(m, n, hit->line), fields);
    fields = json_field(m, n, run->key[KEY_PATH], json_str(m, n, hit->path), fields);
    list = json_cons(m, n, json_wrap(m, n->jobj, fields), list);
  }
  response = !ok ? NULL : failed ? response : walk_value(m, n, run, KEY_HITS, list, &w, 1, skipped);
  walk_free(&w);
  free(h.items);
  return response;
}

/* treeSize (S9 row 20, O-S9-7 (a)): the walk enters each level on the
   device of ROOT (as du -x). Each directory to maxDepth (ROOT at level 0)
   is {"path", "bytes", "files"}: st_blocks times 512 of it and of each
   entry under it, and the count of the entries under it. The largest
   first; after maxHits of them, cut is true. */
static const Value *tree_size(Machine *m, const IoNames *n, const IoRun *run, const Value *root_arg, const Value *opt_arg) {
  const char *root = NULL;
  const Value *response = NULL;
  const Value *list = run->jl_nil;
  WalkOpts o;
  Walk w = {&o, NULL, 0u, 0u, 0u, 0, 1, 0, NULL, 0};
  WalkDir *dirs = NULL;
  uint64_t bytes = 0;
  uint64_t files = 0;
  size_t count = 0;
  size_t shown = 0;
  int failed = 0;
  if (!fs_text(m, root_arg, &root)) return NULL;
  if (root == NULL) return fs_fail(m, "treeSize", NULL, "the path holds a NUL byte");
  if (!walk_opts(m, n, "treeSize", root, opt_arg, 0, &o, &response)) return response;
  response = walk_scan(m, "treeSize", root, &w, &bytes, &files, &failed);
  dirs = failed ? NULL : malloc((w.count + 1u) * sizeof *dirs);
  if (!failed && dirs == NULL) {
    diag_fail(m->diag, "OOM", m->def, "no memory for %zu treeSize folders", w.count + 1u);
    walk_free(&w);
    return NULL;
  }
  if (!failed) {
    dirs[count++] = (WalkDir){root, bytes, files};
    for (size_t i = 0; i < w.count; i++)
      if (w.items[i].kind == KIND_DIR && w.items[i].level <= (uint64_t)o.num[OPT_MAX_DEPTH])
        dirs[count++] = (WalkDir){w.items[i].path, w.items[i].bytes, w.items[i].files};
    qsort(dirs, count, sizeof *dirs, walk_size_order);
  }
  w.cut = w.cut || walk_cap(count, &o);
  shown = walk_cap(count, &o) ? (size_t)o.num[OPT_MAX_HITS] : count;
  for (size_t i = shown; !failed && i > 0u && list != NULL; i--) {
    const WalkDir *d = &dirs[i - 1u];
    const Value *fields = json_field(m, n, run->key[KEY_FILES], json_num(m, n, d->files), run->jf_nil);
    fields = json_field(m, n, run->key[KEY_BYTES], json_num(m, n, d->bytes), fields);
    fields = json_field(m, n, run->key[KEY_PATH], json_str(m, n, arena_text(m, d->path, strlen(d->path))), fields);
    list = json_cons(m, n, json_wrap(m, n->jobj, fields), list);
  }
  response = failed ? response : walk_value(m, n, run, KEY_DIRS, list, &w, 0, 0u);
  free(dirs);
  walk_free(&w);
  return response;
}

/* The trash name of the base name BASE (LEN bytes) at the try N: BASE,
   then BASE with ` N` before the last extension (Q6 (a)). A dot at the
   start of BASE is not an extension. Gives a malloc'd text. */
static char *trash_name(const char *base, size_t len, unsigned n) {
  size_t stem = len;
  int size = 0;
  char *out = NULL;
  for (size_t i = 1u; i < len; i++)
    if (base[i] == '.') stem = i;
  size = n < 2u ? (int)len : snprintf(NULL, 0, "%.*s %u%.*s", (int)stem, base, n, (int)(len - stem), base + stem);
  out = size < 0 ? NULL : malloc((size_t)size + 1u);
  if (out != NULL && n < 2u) memcpy(out, base, len);
  if (out != NULL && n < 2u) out[len] = '\0';
  if (out != NULL && n >= 2u) snprintf(out, (size_t)size + 1u, "%.*s %u%.*s", (int)stem, base, n, (int)(len - stem), base + stem);
  return out;
}

/* Makes missing parents and DIR with mode 0700, independent of umask.
   Existing directories keep their modes. Gives 0, or the errno. */
static int trash_dir(const char *dir) {
  size_t len = strlen(dir);
  char *buf = strdup(dir);
  int error = buf == NULL ? ENOMEM : len == 0u ? ENOENT : 0;
  for (size_t i = 1u; error == 0 && i <= len; i++) {
    struct stat st;
    if (i < len && (buf[i] != '/' || buf[i - 1u] == '/')) continue;
    buf[i] = '\0';
    if (mkdir(buf, 0700) == 0) error = chmod(buf, 0700) == 0 ? 0 : errno;
    else error = errno;
    if (error == EEXIST) error = stat(buf, &st) != 0 ? errno : S_ISDIR(st.st_mode) ? 0 : ENOTDIR;
    buf[i] = dir[i];
  }
  free(buf);
  return error;
}

/* The info text of the XDG trash: `[Trash Info]`, `Path=` the percent
   encoded absolute path, `DeletionDate=` the local time. Gives a
   malloc'd text, or NULL. */
static char *trash_info(const char *path) {
  static const char hex[] = "0123456789ABCDEF";
  char cwd[4096];
  char date[32];
  time_t now = time(NULL);
  struct tm local;
  char *full = path[0] == '/' ? strdup(path) : getcwd(cwd, sizeof cwd) == NULL ? NULL : fs_join(cwd, path);
  size_t len = full == NULL ? 0u : strlen(full);
  char *out = full == NULL ? NULL : malloc(3u * len + 64u);
  size_t at = 0;
  int ok = out != NULL && localtime_r(&now, &local) != NULL && strftime(date, sizeof date, "%Y-%m-%dT%H:%M:%S", &local) != 0u;
  if (ok) at = (size_t)snprintf(out, 32u, "[Trash Info]\nPath=");
  for (size_t i = 0; ok && i < len; i++) {
    unsigned char c = (unsigned char)full[i];
    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || (c != 0u && strchr("-._~/", c) != NULL)) {
      out[at++] = (char)c;
      continue;
    }
    out[at++] = '%';
    out[at++] = hex[c >> 4];
    out[at++] = hex[c & 15u];
  }
  if (ok) snprintf(out + at, 3u * len + 64u - at, "\nDeletionDate=%s\n", date);
  free(full);
  if (!ok) free(out);
  return ok ? out : NULL;
}

/* The macOS form: rename into ROOT (made with mode 0700), at a name
   collision the first free name (trash_name). Another process can make
   the name between the lstat and the rename: a race window. */
static int trash_macos(FsFault *f, const char *root, const char *path, const char *base, size_t len) {
  int error = trash_dir(root);
  int done = 0;
  if (error != 0) return fs_fault(f, root, error, NULL);
  for (unsigned n = 1u; !done; n++) {
    char *name = trash_name(base, len, n);
    char *dest = name == NULL ? NULL : fs_join(root, name);
    int there = dest != NULL && fs_there(dest, &error);
    if (dest == NULL) error = ENOMEM;
    if (!there && error == 0) done = rename(path, dest) == 0 ? 1 : -1;
    if (done < 0 || error != 0) fs_fault(f, path, error != 0 ? error : errno, NULL);
    free(name);
    free(dest);
    if (error != 0) return 0;
  }
  return done > 0;
}

/* The XDG form: ROOT/info/NAME.trashinfo with O_EXCL first, then rename
   into ROOT/files/NAME. When the rename fails, remove the info file. */
static int trash_xdg(FsFault *f, const char *root, const char *path, const char *base, size_t len) {
  char *files = fs_join(root, "files");
  char *info = fs_join(root, "info");
  char *text = trash_info(path);
  int error = files == NULL || info == NULL || text == NULL ? ENOMEM : trash_dir(root);
  int done = 0;
  error = error != 0 ? error : trash_dir(files);
  error = error != 0 ? error : trash_dir(info);
  if (error != 0) fs_fault(f, root, error, NULL);
  for (unsigned n = 1u; error == 0 && !done; n++) {
    char *name = trash_name(base, len, n);
    char *dest = name == NULL ? NULL : fs_join(files, name);
    size_t size = name == NULL ? 0u : strlen(info) + strlen(name) + 12u;
    char *note = size == 0u ? NULL : malloc(size);
    int fd = -1;
    const char *where = root;
    if (note != NULL) snprintf(note, size, "%s/%s.trashinfo", info, name);
    error = dest == NULL || note == NULL ? ENOMEM : 0;
    where = dest == NULL ? root : dest;
    if (error == 0 && !fs_there(dest, &error) && error == 0) {
      where = note;
      fd = open(note, O_WRONLY | O_CREAT | O_EXCL, 0600);
      if (fd >= 0) {
        error = fchmod(fd, 0600) == 0 ? 0 : errno;
        if (error == 0) error = fs_write_all(fd, text, strlen(text));
      } else error = errno == EEXIST ? 0 : errno;
      if (fd >= 0 && close(fd) != 0 && error == 0) error = errno;
      if (fd >= 0 && error == 0) done = rename(path, dest) == 0 ? 1 : -1;
      if (done < 0) error = errno;
      if (done < 0) where = path;
      /* The info file of a failed rename (the trashed item is never
         unlinked). */
      if (fd >= 0 && done <= 0) unlink(note);
    }
    if (error != 0) fs_fault(f, where, error, NULL);
    free(name);
    free(dest);
    free(note);
  }
  free(files);
  free(info);
  free(text);
  return done > 0;
}

/* trash (S6 row 9, Q6 (a)): rename into the trash, never unlink. At EXDEV
   inl (never a copy and an unlink). No trash root (no HOME) gives inl. */
static const Value *trash_path(Machine *m, const IoRun *run, const Value *arg) {
  const char *path = NULL;
  const char *base = NULL;
  struct stat st;
  FsFault f = {NULL, 0, NULL};
  size_t len = 0;
  int ok = 0;
  if (!fs_text(m, arg, &path)) return NULL;
  if (path == NULL) return fs_fail(m, "trash", NULL, "the path holds a NUL byte");
  if (lstat(path, &st) != 0) return fs_fail(m, "trash", path, strerror(errno));
  if (run->env->trash_root == NULL) return fs_fail(m, "trash", path, "there is no trash directory (no HOME)");
  len = strlen(path);
  while (len > 1u && path[len - 1u] == '/') len--;
  base = path + len;
  while (base > path && base[-1] != '/') base--;
  ok = run->env->trash_form == TRASH_MACOS ? trash_macos(&f, run->env->trash_root, path, base, (size_t)(path + len - base))
                                           : trash_xdg(&f, run->env->trash_root, path, base, (size_t)(path + len - base));
  return ok ? fs_unit(m) : fs_fault_value(m, "trash", &f);
}

/* ---- ollama (S7) ---- */

#define OLLAMA_PORT 11434u
/* The size limit of a raw response (S7 Q10 (a)). */
#define OLLAMA_LIMIT ((size_t)64 << 20)
#define OLLAMA_CUT "the stream ends before its end"

const char *ollama_endpoint(const char *text, OllamaEndpoint *out) {
  const char *s = text == NULL || text[0] == '\0' ? "127.0.0.1" : text;
  const char *host = NULL;
  const char *end = NULL;
  const char *rest = NULL;
  unsigned long port = OLLAMA_PORT;
  size_t len = 0;
  out->host[0] = '\0';
  out->port = OLLAMA_PORT;
  out->v6 = 0;
  if (strncmp(s, "https://", 8u) == 0) return "https is not supported";
  if (strncmp(s, "http://", 7u) == 0) s += 7;
  if (strchr(s, '/') != NULL) return "a path is not supported";
  out->v6 = s[0] == '[';
  host = out->v6 ? s + 1 : s;
  end = out->v6 ? strchr(host, ']') : host + strcspn(host, ":");
  if (end == NULL) return "the host has no ]";
  rest = out->v6 ? end + 1 : end;
  len = (size_t)(end - host);
  if (len == 0u) return "the host is empty";
  if (len >= sizeof out->host) return "the host is longer than 255 bytes";
  if (rest[0] != '\0' && rest[0] != ':') return "the text after the host is not a port";
  if (rest[0] == ':') {
    size_t count = strspn(rest + 1, "0123456789");
    port = count == 0u || count > 5u || rest[1 + count] != '\0' ? 0ul : strtoul(rest + 1, NULL, 10);
    if (port < 1ul || port > 65535ul) return "the port is not 1 to 65535";
  }
  memcpy(out->host, host, len);
  out->host[len] = '\0';
  out->port = (unsigned)port;
  return NULL;
}

/* The first SIZE bytes NEEDLE in the LEN bytes at HAY, or NULL. */
static char *ollama_seek(char *hay, size_t len, const char *needle, size_t size) {
  for (size_t i = 0; i + size <= len; i++) {
    if (memcmp(hay + i, needle, size) == 0) return hay + i;
  }
  return NULL;
}

/* 1 when the LEN bytes at A are the lower case NAME, without case. */
static int ollama_name(const char *a, size_t len, const char *name) {
  size_t i = 0;
  while (i < len && name[i] != '\0' && (a[i] >= 'A' && a[i] <= 'Z' ? a[i] + 32 : a[i]) == name[i]) i++;
  return i == len && name[i] == '\0';
}

/* 1 when the LEN bytes at A hold the lower case WORD, without case. */
static int ollama_holds(const char *a, size_t len, const char *word) {
  size_t size = strlen(word);
  for (size_t i = 0; i + size <= len; i++) {
    if (ollama_name(a + i, size, word)) return 1;
  }
  return 0;
}

static int ollama_hex(char c) {
  return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
}

/* The path (S7 Q2 (a)): a / first, and no byte at or below 0x20 and no
   0x7F (no request smuggling). Returns NULL, or the error text. */
static const char *ollama_path(const char *path) {
  if (path[0] != '/') return "the path does not start with /";
  for (const char *p = path; *p != '\0'; p++) {
    if ((unsigned char)*p <= 0x20u || (unsigned char)*p == 0x7Fu) return "the path holds a space or a control byte";
  }
  return NULL;
}

/* http://HOST:PORT then the path, in the arena (S7 Q18 (a)). */
static const char *ollama_url(Machine *m, const OllamaEndpoint *ep, const char *path) {
  const char *l = ep->v6 ? "[" : "";
  const char *r = ep->v6 ? "]" : "";
  int len = snprintf(NULL, 0, "http://%s%s%s:%u%s", l, ep->host, r, ep->port, path);
  char *url = len < 0 ? NULL : arena_alloc(m->arena, (size_t)len + 1u);
  if (url == NULL) {
    diag_fail(m->diag, "OOM", m->def, "no memory for the URL of ollama");
    return NULL;
  }
  snprintf(url, (size_t)len + 1u, "http://%s%s%s:%u%s", l, ep->host, r, ep->port, path);
  return url;
}

/* Connects to EP (getaddrinfo, then each address). Gives the socket, or
   -1 and *ERROR: the gai_strerror text or the strerror of the last
   connect. TIMEOUT_MS 0: no timeout (S7 Q9 (a)). */
static int ollama_connect(const OllamaEndpoint *ep, uint32_t timeout_ms, const char **error) {
  struct addrinfo hints;
  struct addrinfo *list = NULL;
  struct timeval tv;
  char port[8];
  int fd = -1;
  int last = ECONNREFUSED;
  int got = 0;
  memset(&hints, 0, sizeof hints);
  hints.ai_family = AF_UNSPEC;
  hints.ai_socktype = SOCK_STREAM;
  snprintf(port, sizeof port, "%u", ep->port);
  got = getaddrinfo(ep->host, port, &hints, &list);
  if (got != 0) {
    *error = gai_strerror(got);
    return -1;
  }
  tv.tv_sec = (time_t)(timeout_ms / 1000u);
  tv.tv_usec = (suseconds_t)((timeout_ms % 1000u) * 1000u);
  for (const struct addrinfo *a = list; a != NULL && fd < 0; a = a->ai_next) {
    fd = socket(a->ai_family, a->ai_socktype, a->ai_protocol);
    if (fd >= 0 && timeout_ms != 0u)
      (void)(setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof tv) | setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof tv));
    if (fd < 0) last = errno;
    if (fd >= 0 && connect(fd, a->ai_addr, a->ai_addrlen) != 0) {
      last = errno;
      close(fd);
      fd = -1;
    }
  }
  freeaddrinfo(list);
  *error = fd < 0 ? strerror(last) : NULL;
  return fd;
}

static const char *ollama_errno(int error, const char *timed_out) {
  return error == EAGAIN || error == EWOULDBLOCK ? timed_out : strerror(error);
}

/* Writes the request (S7 Q5 (a)): POST, the 4 headers, then BODY.
   Returns NULL, or the error text. */
static const char *ollama_request(int fd, const OllamaEndpoint *ep, const char *path, const Value *body) {
  const char *l = ep->v6 ? "[" : "";
  const char *r = ep->v6 ? "]" : "";
  const char *form = "POST %s HTTP/1.1\r\nHost: %s%s%s:%u\r\nContent-Type: application/json\r\nContent-Length: %llu\r\n"
                     "Connection: close\r\n\r\n";
  int len = snprintf(NULL, 0, form, path, l, ep->host, r, ep->port, (unsigned long long)body->nat);
  char *head = len < 0 ? NULL : malloc((size_t)len + 1u);
  int error = 0;
  if (head == NULL) return "no memory for the request";
  snprintf(head, (size_t)len + 1u, form, path, l, ep->host, r, ep->port, (unsigned long long)body->nat);
  error = fs_write_all(fd, head, (size_t)len);
  error = error != 0 ? error : fs_write_all(fd, body->name, (size_t)body->nat);
  free(head);
  return error == 0 ? NULL : ollama_errno(error, "the write timed out");
}

/* Reads to the close (Connection: close) into *BYTES (malloc'd, *LEN
   bytes), at most OLLAMA_LIMIT bytes (S7 Q10 (a)). Returns NULL, or the
   error text. */
static const char *ollama_read(int fd, char **bytes, size_t *len) {
  const char *error = NULL;
  size_t cap = 0;
  ssize_t got = 1;
  *len = 0;
  while (error == NULL && got != 0) {
    size_t grow = *len < cap ? cap : cap == 0u ? 65536u : cap * 2u;
    char *more = grow == cap ? *bytes : realloc(*bytes, grow);
    if (more == NULL) error = "no memory for the response";
    *bytes = more == NULL ? *bytes : more;
    cap = more == NULL ? cap : grow;
    got = error == NULL ? read(fd, *bytes + *len, cap - *len) : 0;
    if (got > 0) *len += (size_t)got;
    if (got < 0 && errno != EINTR) error = ollama_errno(errno, "the read timed out");
    if (*len > OLLAMA_LIMIT) error = "the response is larger than 67108864 bytes";
  }
  return error;
}

/* The chunked body (S7 Q6 (a)): hex size, `;` extensions skipped, the
   trailer after the 0 chunk skipped. Decodes in place into *OUT bytes.
   Returns NULL, or the error text. */
static const char *ollama_chunks(char *body, size_t len, size_t *out) {
  size_t at = 0;
  size_t put = 0;
  int done = 0;
  while (!done) {
    const char *eol = ollama_seek(body + at, len - at, "\r\n", 2u);
    size_t size = 0;
    size_t digits = 0;
    while (at + digits < len && digits < 16u && ollama_hex(body[at + digits]) >= 0) {
      size = size * 16u + (size_t)ollama_hex(body[at + digits]);
      digits++;
    }
    if (eol == NULL) return OLLAMA_CUT;
    if (digits == 0u || digits == 16u || (body[at + digits] != ';' && body[at + digits] != '\r')) return "a chunk size is not valid";
    at = (size_t)(eol - body) + 2u;
    if (size == 0u) {
      if (len - at < 2u || (memcmp(body + at, "\r\n", 2u) != 0
          && ollama_seek(body + at, len - at, "\r\n\r\n", 4u) == NULL)) return OLLAMA_CUT;
      done = 1;
    } else if (len - at < size + 2u) {
      return OLLAMA_CUT;
    } else if (memcmp(body + at + size, "\r\n", 2u) != 0) {
      return "a chunk does not end with CRLF";
    } else {
      memmove(body + put, body + at, size);
      put += size;
      at += size + 2u;
    }
  }
  *out = put;
  return NULL;
}

/* The status line, the headers to the first CRLF CRLF (the names without
   case) and the body (S7 Q6 (a)): chunked, else Content-Length, else the
   bytes to the close. Returns NULL, or the error text. */
static const char *ollama_decode(char *bytes, size_t len, unsigned *status, char **body, size_t *body_len) {
  char *end = bytes == NULL ? NULL : ollama_seek(bytes, len, "\r\n\r\n", 4u);
  char *line = NULL;
  int chunked = 0;
  int sized = 0;
  unsigned long long length = 0;
  size_t rest = 0;
  if (len < 13u || (memcmp(bytes, "HTTP/1.0 ", 9u) != 0 && memcmp(bytes, "HTTP/1.1 ", 9u) != 0) || bytes[9] < '0' || bytes[9] > '9'
      || bytes[10] < '0' || bytes[10] > '9' || bytes[11] < '0' || bytes[11] > '9' || (bytes[12] != ' ' && bytes[12] != '\r'))
    return "the status line is not valid";
  if (end == NULL) return "the headers do not end with CRLF CRLF";
  *status = (unsigned)((bytes[9] - '0') * 100 + (bytes[10] - '0') * 10 + (bytes[11] - '0'));
  line = ollama_seek(bytes, (size_t)(end - bytes) + 2u, "\r\n", 2u) + 2;
  while (line < end + 2) {
    char *eol = ollama_seek(line, (size_t)(end + 2 - line), "\r\n", 2u);
    char *colon = memchr(line, ':', (size_t)(eol - line));
    char *value = colon == NULL ? NULL : colon + 1;
    if (colon == NULL) return "a header line is not valid";
    while (value < eol && (*value == ' ' || *value == '\t')) value++;
    if (ollama_name(line, (size_t)(colon - line), "transfer-encoding") && ollama_holds(value, (size_t)(eol - value), "chunked"))
      chunked = 1;
    if (ollama_name(line, (size_t)(colon - line), "content-length")) {
      const char *last = eol;
      size_t count = 0;
      while (last > value && (last[-1] == ' ' || last[-1] == '\t')) last--;
      while (value + count < last && value[count] >= '0' && value[count] <= '9') count++;
      if (count == 0u || count > 19u || value + count != last) return "the Content-Length is not valid";
      length = strtoull(value, NULL, 10);
      sized = 1;
    }
    line = eol + 2;
  }
  *body = end + 4;
  rest = len - (size_t)(end + 4 - bytes);
  if (chunked) return ollama_chunks(*body, rest, body_len);
  if (sized && length > rest) return OLLAMA_CUT;
  *body_len = sized ? (size_t)length : rest;
  return NULL;
}

/* The `error` string of the Json object V, or NULL. */
static const Value *ollama_error_field(const IoNames *n, const Value *v) {
  const Value *f = val_is(v, OP_CTOR) && v->inst == n->jobj ? v->args[0] : NULL;
  while (f != NULL && val_is(f, OP_CTOR) && f->inst == n->jf_cons) {
    const Value *key = f->args[0];
    const Value *value = f->args[1];
    if (key->kind == VAL_TEXT && key->nat == 5u && memcmp(key->name, "error", 5u) == 0 && val_is(value, OP_CTOR) && value->inst == n->jstr
        && value->args[0]->kind == VAL_TEXT)
      return value->args[0];
    f = f->args[2];
  }
  return NULL;
}

/* inl of `ollama: URL: NNN: TEXT` (S7 Q7 (a)): TEXT is the `error`
   string of a JSON object body, else the body bytes (at most 512). */
static const Value *ollama_status_fail(Machine *m, const IoNames *n, const char *url, unsigned status, const char *body, size_t len) {
  const Value *text = arena_text(m, body, len);
  const Value *parsed = text == NULL ? NULL : json_parse_value(m, text);
  const Value *error = parsed != NULL && val_is(parsed, OP_INR) ? ollama_error_field(n, parsed->args[0]) : NULL;
  size_t size = error != NULL ? (size_t)error->nat : len > 512u ? 512u : len;
  int prefix;
  char *bytes;
  if (parsed == NULL) return NULL;
  prefix = snprintf(NULL, 0, "ollama: %s: %03u: ", url, status);
  bytes = prefix < 0 ? NULL : arena_alloc(m->arena, (size_t)prefix + size + 1u);
  if (bytes == NULL) {
    diag_fail(m->diag, "OOM", m->def, "no memory for the error text of ollama");
    return NULL;
  }
  snprintf(bytes, (size_t)prefix + 1u, "ollama: %s: %03u: ", url, status);
  if (size > 0u) memcpy(bytes + prefix, error != NULL ? error->name : body, size);
  bytes[(size_t)prefix + size] = '\0';
  text = val_text(m, bytes, (size_t)prefix + size);
  return text == NULL ? NULL : val_make(m, OP_INL, 0, 1, text, NULL, NULL);
}

/* The NDJSON lines of BODY (S7 Q8 (a)): an empty line (or \r only) is
   skipped, a last line with no \n is a line, each line goes to
   jsonParse. inr (jarr) of the objects in order, else inl of
   `ollama: URL: line N: TEXT`. */
static const Value *ollama_lines(Machine *m, const IoNames *n, const IoRun *run, const char *url, const char *body, size_t len) {
  const Value **items = NULL;
  const Value *list = run->jl_nil;
  const Value *fail = NULL;
  size_t count = 0;
  size_t at = 0;
  unsigned line = 0;
  int halt = 0;
  while (at < len && !halt) {
    const char *nl = memchr(body + at, '\n', len - at);
    size_t end = nl == NULL ? len : (size_t)(nl - body);
    size_t size = end > at && body[end - 1u] == '\r' ? end - at - 1u : end - at;
    const Value *text = size == 0u ? NULL : arena_text(m, body + at, size);
    const Value *parsed = text == NULL ? NULL : json_parse_value(m, text);
    const Value **more = parsed != NULL && val_is(parsed, OP_INR) ? realloc(items, (count + 1u) * sizeof *items) : items;
    line++;
    if (size > 0u && parsed != NULL && !val_is(parsed, OP_INR)) {
      char detail[600];
      snprintf(detail, sizeof detail, "line %u: %.*s", line, (int)parsed->args[0]->nat, parsed->args[0]->name);
      fail = fs_fail(m, "ollama", url, detail);
      halt = 1;
    } else if (size > 0u && (parsed == NULL || more == NULL)) {
      if (parsed != NULL) diag_fail(m->diag, "OOM", m->def, "no memory for the lines of a response");
      halt = 1;
    } else if (size > 0u) {
      items = more;
      items[count++] = parsed->args[0];
    }
    at = end + 1u;
  }
  for (size_t i = count; !halt && i > 0u && list != NULL; i--)
    list = json_cons(m, n, items[i - 1u], list);
  free(items);
  return halt ? fail : fs_ok(m, json_wrap(m, n->jarr, list));
}

/* ollama (S7): POST PATH with the jsonRender text of BODY to the endpoint
   of the env (one connection, Connection: close). A 2xx status gives inr
   (jarr) of the NDJSON objects (Q3 (a)). */
static const Value *ollama_call(Machine *m, const IoNames *n, const IoRun *run, const Value *path_arg, const Value *body_arg) {
  OllamaEndpoint ep;
  const char *path = NULL;
  const char *error = NULL;
  const char *url = NULL;
  const Value *body = NULL;
  const Value *result = NULL;
  char *bytes = NULL;
  char *reply = NULL;
  size_t len = 0;
  size_t reply_len = 0;
  unsigned status = 0;
  int fd = -1;
  if (!fs_text(m, path_arg, &path)) return NULL;
  if (path == NULL) return fs_fail(m, "ollama", NULL, "the path holds a NUL byte");
  error = ollama_path(path);
  if (error != NULL) return fs_fail(m, "ollama", path, error);
  error = ollama_endpoint(run->env->ollama_host, &ep);
  if (error != NULL) return fs_fail(m, "ollama", "OLLAMA_HOST", error);
  url = ollama_url(m, &ep, path);
  body = url == NULL ? NULL : json_render_value(m, body_arg);
  if (body == NULL) return NULL;
  if (body->kind != VAL_TEXT) return fs_fail(m, "ollama", url, "the body does not render to a JSON text");
  fd = ollama_connect(&ep, run->env->ollama_timeout_ms, &error);
  error = fd < 0 ? error : ollama_request(fd, &ep, path, body);
  error = error != NULL ? error : ollama_read(fd, &bytes, &len);
  if (fd >= 0) close(fd);
  error = error != NULL ? error : ollama_decode(bytes, len, &status, &reply, &reply_len);
  result = error != NULL ? fs_fail(m, "ollama", url, error)
         : status < 200u || status > 299u ? ollama_status_fail(m, n, url, status, reply, reply_len)
         : ollama_lines(m, n, run, url, reply, reply_len);
  free(bytes);
  return result;
}

/* The shared values of a run. Gives 0 after an OOM diagnostic. */
static int io_run_init(Machine *m, const IoNames *n, const IoEnv *env, IoRun *run) {
  int ok = 1;
  run->env = env;
  for (int i = 0; i < KEY_COUNT; i++) {
    run->key[i] = val_text(m, key_names[i], strlen(key_names[i]));
    ok = ok && run->key[i] != NULL;
  }
  for (int i = 0; i < KIND_COUNT; i++) {
    run->kind[i] = json_str(m, n, val_text(m, kind_names[i], strlen(kind_names[i])));
    ok = ok && run->kind[i] != NULL;
  }
  run->jl_nil = val_ctor(m, n->jl_nil, NULL, 0u);
  run->jf_nil = val_ctor(m, n->jf_nil, NULL, 0u);
  return ok && run->jl_nil != NULL && run->jf_nil != NULL;
}

/* One layer of *V. Returns -1 to go on, 0 at ret, or 1 after a
   diagnostic. */
static int io_step(Machine *m, const IoNames *n, const IoRun *run, const Value **v) {
  const Value *layer = eval_out(m, n->io, *v);
  const Value *const *field = layer == NULL ? NULL : layer->args + m->families[n->io].param_count + 1u;
  const Value *response = NULL;
  const Value *next = NULL;
  if (layer == NULL) return 1;
  switch (layer_of(n, layer)) {
  case LAYER_RET:
    return 0;
  case LAYER_TAU:
    *v = field[0];
    return -1;
  case LAYER_READ_LINE:
    response = read_line(m, run->env->in);
    next = field[0];
    break;
  case LAYER_ARGS:
    response = args_json(m, n, run->env->argc, run->env->argv);
    next = field[0];
    break;
  case LAYER_WRITE:
    if (!write_text(m, field[0], run->env->out)) return 1;
    m->fuel = run->env->budget;
    *v = field[1];
    return -1;
  case LAYER_LIST_DIR:
    response = list_dir(m, n, run, field[0]);
    next = field[1];
    break;
  case LAYER_FIND:
    response = find_paths(m, n, run, field[0], field[1]);
    next = field[2];
    break;
  case LAYER_READ_FILE:
    response = read_file(m, field[0]);
    next = field[1];
    break;
  case LAYER_SEARCH:
    response = search_text(m, n, run, field[0], field[1]);
    next = field[2];
    break;
  case LAYER_DISK_USAGE:
    response = disk_usage(m, n, run, field[0]);
    next = field[1];
    break;
  case LAYER_MAKE_DIR:
    response = make_dir(m, field[0]);
    next = field[1];
    break;
  case LAYER_MOVE:
    response = move_path(m, run, field[0], field[1]);
    next = field[2];
    break;
  case LAYER_COPY:
    response = copy_path(m, field[0], field[1]);
    next = field[2];
    break;
  case LAYER_TRASH:
    response = trash_path(m, run, field[0]);
    next = field[1];
    break;
  case LAYER_OLLAMA:
    response = ollama_call(m, n, run, field[0], field[1]);
    next = field[2];
    break;
  case LAYER_STAT:
    response = stat_path(m, n, run, field[0]);
    next = field[1];
    break;
  case LAYER_REAL_PATH:
    response = real_path(m, field[0]);
    next = field[1];
    break;
  case LAYER_NOW:
    response = now_seconds(m);
    next = field[0];
    break;
  case LAYER_READ_FILE_MAX:
    response = read_file_max(m, field[0], field[1]);
    next = field[2];
    break;
  case LAYER_FIND_MAX:
    response = find_max(m, n, run, field[0], field[1], field[2]);
    next = field[3];
    break;
  case LAYER_SEARCH_MAX:
    response = search_max(m, n, run, field[0], field[1], field[2]);
    next = field[3];
    break;
  case LAYER_TREE_SIZE:
    response = tree_size(m, n, run, field[0], field[1]);
    next = field[2];
    break;
  case LAYER_MOVE_EXCL:
    response = move_excl(m, run, field[0], field[1]);
    next = field[2];
    break;
  case LAYER_APPEND_LOG:
    response = append_log(m, run, field[0]);
    next = field[1];
    break;
  case LAYER_CONFIRM:
    response = confirm_tty(m, run, field[0]);
    next = field[1];
    break;
  case LAYER_GET_ENV:
    response = get_env(m, field[0]);
    next = field[1];
    break;
  case LAYER_OTHER:
    diag_fail(m->diag, "INTERNAL", m->def, "the IO driver found a layer that is not an IO constructor");
    return 1;
  }
  if (response == NULL) return 1;
  m->fuel = run->env->budget;
  *v = eval_apply(m, next, response);
  return *v == NULL ? 1 : -1;
}

int io_run(Machine *m, const Value *v, const IoEnv *env) {
  IoNames n;
  IoRun run;
  int status = v == NULL || !io_names(m, &n) || !io_run_init(m, &n, env, &run) ? 1 : -1;
  m->fuel = env->budget;
  while (status < 0)
    status = io_step(m, &n, &run, &v);
  return status;
}
