/* The terminal runner (S5 Q10 (a)). Each test/term/NAME.lang is a fixture.
   NAME.code holds a number or a diagnostic code. A number gives a run
   fixture: langc builds build/term/NAME, the runner runs it with the lines
   of NAME.args as the arguments (no file: none) and NAME.in as the standard
   input (no file: /dev/null), and compares the standard output with
   NAME.out and the exit code with the number. If NAME.err exists, the
   standard error must start with its text. A code gives a refusal
   fixture: langc builds into build/term/none/NAME, a directory that does
   not exist, and must exit 1 with "langc: CODE: " at the start of the
   standard error. An fs row (S6a, S6b) first gets its own tree under
   build/fs/term/NAME from the table fs_items. The rows trash-home and
   append-log (S9) run with a copy of the environment that has HOME under
   build/fs/term/NAME (fixture_env), never the real HOME. An ollama row
   (S7) runs with a copy of the environment that has
   OLLAMA_HOST=127.0.0.1:PORT, PORT the port of the mock of
   test/mock-ollama.c (ollama-refused and ollama-chat-down:  port 1, no
   listener). The row ollama-timeout also gets
   AGENT_LANG_OLLAMA_TIMEOUT_MS=200, and the row timeout-bad gets
   AGENT_LANG_OLLAMA_TIMEOUT_MS=2s (S9).
   The runner forks the mock child before the rows and ends it after them.
   An example row (S8 Q12 (a)) has no NAME.lang:  the table example_rows
   gives its example, and langc builds examples/EXAMPLE.lang.
   The runner writes only under build/term/ and build/fs/term/. */
#define _POSIX_C_SOURCE 200809L
/* POSIX_SPAWN_SETSID is not POSIX (S9 PLAN 10.4). */
#ifdef __APPLE__
#define _DARWIN_C_SOURCE
#else
#define _GNU_SOURCE
#endif
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#define MOCK_SCRIPT_ONLY
#include "mock-ollama.c"

extern char **environ;

#define MAX_FIXTURES 64
#define MAX_ARGS 16
#define MAX_ENV 512
#define NAME_BYTES 128
#define PATH_BYTES 512
#define TEXT_BYTES 65536

static char names[MAX_FIXTURES][NAME_BYTES];

/* The port of the mock (main sets it before the rows). */
static unsigned mock_port = 0;

/* Runs ARGV with the standard streams IN, OUT and ERR and the environment
   ENVP. Returns the exit code, or -1. The child is the leader of a new
   session (S9 PLAN 10.4): it has no controlling terminal, thus confirm
   gives false and an interactive make check does not wait. */
static int run(char *const *argv, const char *in, const char *out, const char *err, char *const *envp) {
  posix_spawn_file_actions_t actions;
  posix_spawnattr_t attr;
  pid_t pid;
  int status = 0;
  int spawned;
  posix_spawnattr_init(&attr);
  posix_spawnattr_setflags(&attr, POSIX_SPAWN_SETSID);
  posix_spawn_file_actions_init(&actions);
  posix_spawn_file_actions_addopen(&actions, 0, in, O_RDONLY, 0);
  posix_spawn_file_actions_addopen(&actions, 1, out, O_WRONLY | O_CREAT | O_TRUNC, 0644);
  posix_spawn_file_actions_addopen(&actions, 2, err, O_WRONLY | O_CREAT | O_TRUNC, 0644);
  spawned = posix_spawn(&pid, argv[0], &actions, &attr, argv, envp) == 0;
  posix_spawn_file_actions_destroy(&actions);
  posix_spawnattr_destroy(&attr);
  if (!spawned || waitpid(pid, &status, 0) != pid) return -1;
  return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
}

/* Reads at most CAP - 1 bytes of PATH into BUF with a NUL after them.
   Returns the length, or -1 if the file does not open. */
static long slurp(const char *path, char *buf, size_t cap) {
  FILE *file = fopen(path, "rb");
  size_t len;
  buf[0] = '\0';
  if (!file) return -1;
  len = fread(buf, 1, cap - 1, file);
  buf[len] = '\0';
  fclose(file);
  return (long)len;
}

/* Each line is one argument, including an empty line. The line "" also
   denotes an empty argument, without a blank line at the end of the file.
   A final newline terminates its argument without adding another one. */
static int fixture_args(char *text, char **argv, int cap) {
  int count = 0;
  char *line = text;
  while (*line != '\0' && count < cap) {
    char *end = strchr(line, '\n');
    if (end != NULL) *end = '\0';
    argv[count++] = strcmp(line, "\"\"") == 0 ? line + 2 : line;
    if (end == NULL) break;
    line = end + 1;
  }
  return count;
}

static int exists(const char *path) {
  struct stat info;
  return stat(path, &info) == 0;
}

/* The fs rows (S6a) and their trees. Each row gets its own directory
   build/fs/term/NAME. Each item is a directory, a file with LEN bytes of
   TEXT or a link to TEXT, at PATH under that directory. A directory comes
   before its items. */
typedef enum { FS_DIR, FS_FILE, FS_LINK } FsKind;

typedef struct {
  const char *row;
  FsKind kind;
  const char *path;
  const char *text;
  size_t len;
} FsItem;

static const char *const fs_rows[] = {"append-log", "copy-tree", "disk-usage", "find-glob", "find-max", "list-dir",
  "make-dir", "move-excl", "move-refuse", "organize-apply", "organize-collide", "organize-empty-arg", "organize-plan",
  "read-file", "read-file-max", "real-path", "search-max", "search-text", "stat-file", "trash-home", "tree-size"};

static const FsItem fs_items[] = {
  {"list-dir", FS_FILE, "b.txt", "b\n", 2},
  {"list-dir", FS_FILE, "a.txt", "a\n", 2},
  {"list-dir", FS_DIR, "sub", NULL, 0},
  {"list-dir", FS_LINK, "l", "a.txt", 0},
  {"find-glob", FS_FILE, "a.c", "", 0},
  {"find-glob", FS_FILE, "b.h", "", 0},
  {"find-glob", FS_DIR, "sub", NULL, 0},
  {"find-glob", FS_FILE, "sub/c.c", "", 0},
  {"find-glob", FS_DIR, "sub/deep", NULL, 0},
  {"find-glob", FS_FILE, "sub/deep/d.c", "", 0},
  {"find-glob", FS_LINK, "link", "sub", 0},
  {"read-file", FS_FILE, "note.txt", "line one\nline two\n", 18},
  {"search-text", FS_FILE, "a.txt", "one apple\ntwo\n", 14},
  {"search-text", FS_FILE, "b.txt", "apple pie", 9},
  {"search-text", FS_FILE, "bin.dat", "apple\0x\n", 8},
  {"move-refuse", FS_FILE, "a.txt", "a\n", 2},
  {"move-refuse", FS_FILE, "b.txt", "b\n", 2},
  {"copy-tree", FS_DIR, "d", NULL, 0},
  {"copy-tree", FS_FILE, "d/f.txt", "f\n", 2},
  {"copy-tree", FS_DIR, "d/sub", NULL, 0},
  {"copy-tree", FS_LINK, "d/l", "f.txt", 0},
  {"trash-home", FS_FILE, "a.txt", "a\n", 2},
  {"trash-home", FS_DIR, "home", NULL, 0},
  {"append-log", FS_DIR, "home", NULL, 0},
  {"move-excl", FS_FILE, "a.txt", "a\n", 2},
  {"read-file-max", FS_FILE, "f.txt", "0123456789", 10},
  {"real-path", FS_DIR, "d", NULL, 0},
  {"stat-file", FS_FILE, "a.txt", "a\n", 2},
  {"find-max", FS_FILE, "a.c", "a\n", 2},
  {"find-max", FS_FILE, "b.h", "", 0},
  {"find-max", FS_DIR, "sub", NULL, 0},
  {"find-max", FS_FILE, "sub/c.c", "", 0},
  {"search-max", FS_FILE, "a.txt", "one apple\n", 10},
  {"search-max", FS_FILE, "b.txt", "apple pie and more\n", 19},
  {"tree-size", FS_DIR, "d", NULL, 0},
  {"tree-size", FS_FILE, "d/f.txt", "f\n", 2},
  {"tree-size", FS_FILE, "g.txt", "g\n", 2},
  {"organize-plan", FS_FILE, "a.txt", "a\n", 2},
  {"organize-plan", FS_FILE, "b.TXT", "b\n", 2},
  {"organize-plan", FS_FILE, "c.md", "c\n", 2},
  {"organize-plan", FS_FILE, ".hidden", "h\n", 2},
  {"organize-plan", FS_FILE, "noext", "n\n", 2},
  {"organize-plan", FS_FILE, "x.tar.gz", "x\n", 2},
  {"organize-plan", FS_DIR, "sub", NULL, 0},
  {"organize-plan", FS_LINK, "l", "a.txt", 0},
  {"organize-apply", FS_FILE, "a.txt", "a\n", 2},
  {"organize-apply", FS_FILE, "b.TXT", "b\n", 2},
  {"organize-apply", FS_FILE, "c.md", "c\n", 2},
  {"organize-apply", FS_FILE, ".hidden", "h\n", 2},
  {"organize-apply", FS_FILE, "noext", "n\n", 2},
  {"organize-apply", FS_FILE, "x.tar.gz", "x\n", 2},
  {"organize-apply", FS_DIR, "sub", NULL, 0},
  {"organize-apply", FS_LINK, "l", "a.txt", 0},
  {"organize-collide", FS_FILE, "a.txt", "a\n", 2},
  {"organize-collide", FS_FILE, "b.TXT", "b\n", 2},
  {"organize-collide", FS_FILE, "c.md", "c\n", 2},
  {"organize-collide", FS_FILE, ".hidden", "h\n", 2},
  {"organize-collide", FS_FILE, "noext", "n\n", 2},
  {"organize-collide", FS_FILE, "x.tar.gz", "x\n", 2},
  {"organize-collide", FS_DIR, "sub", NULL, 0},
  {"organize-collide", FS_LINK, "l", "a.txt", 0},
  {"organize-collide", FS_DIR, "txt", NULL, 0},
  {"organize-collide", FS_FILE, "txt/a.txt", "old\n", 4},
  {"organize-empty-arg", FS_FILE, "a.txt", "a\n", 2},
};

/* The example rows (S8 Q12 (a)):  a row with no test/term/NAME.lang
   builds examples/EXAMPLE.lang, thus a mutant of an example dies at its
   row. */
typedef struct {
  const char *row;
  const char *example;
} ExampleRow;

static const ExampleRow example_rows[] = {
  {"ollama-chat-down", "chat"},
  {"ollama-chat-loop", "chat"},
  {"organize-apply", "organize"},
  {"organize-collide", "organize"},
  {"organize-empty-arg", "organize"},
  {"organize-plan", "organize"},
};

/* Writes the source of the fixture NAME to SOURCE:  examples/EXAMPLE.lang
   for an example row, else test/term/NAME.lang. */
static void fixture_source(const char *name, char *source, size_t cap) {
  const char *example = NULL;
  size_t i;
  for (i = 0; i < sizeof example_rows / sizeof example_rows[0]; i++)
    if (example == NULL && strcmp(example_rows[i].row, name) == 0) example = example_rows[i].example;
  if (example != NULL)
    snprintf(source, cap, "examples/%s.lang", example);
  else
    snprintf(source, cap, "test/term/%s.lang", name);
}

/* Makes build/fs/term/NAME and its items when NAME is an fs row. Returns 0
   and writes a FAIL line if a step fails, else 1. */
static int fs_tree(const char *name) {
  char path[PATH_BYTES];
  size_t i;
  int row = 0;
  for (i = 0; i < sizeof fs_rows / sizeof fs_rows[0]; i++) row = row || strcmp(fs_rows[i], name) == 0;
  if (!row) return 1;
  snprintf(path, sizeof path, "build/fs/term/%s", name);
  if (mkdir(path, 0755) != 0) {
    printf("FAIL terminal %s: cannot make %s\n", name, path);
    return 0;
  }
  for (i = 0; i < sizeof fs_items / sizeof fs_items[0]; i++) {
    const FsItem *item = &fs_items[i];
    FILE *file;
    int ok = 0;
    if (strcmp(item->row, name) != 0) continue;
    snprintf(path, sizeof path, "build/fs/term/%s/%s", name, item->path);
    switch (item->kind) {
    case FS_DIR:
      ok = mkdir(path, 0755) == 0;
      break;
    case FS_LINK:
      ok = symlink(item->text, path) == 0;
      break;
    case FS_FILE:
      file = fopen(path, "wb");
      ok = file != NULL && fwrite(item->text, 1, item->len, file) == item->len;
      ok = file != NULL && fclose(file) == 0 && ok;
      break;
    }
    if (!ok) {
      printf("FAIL terminal %s: cannot make %s\n", name, path);
      return 0;
    }
  }
  return 1;
}

static int by_name(const void *a, const void *b) {
  return strcmp((const char *)a, (const char *)b);
}

/* Puts the names of the test/term/NAME.lang files and the example rows in
   NAMES in order. Returns the count, or -1. */
static int fixtures(void) {
  DIR *dir = opendir("test/term");
  struct dirent *entry;
  size_t i;
  int count = 0;
  if (!dir) return -1;
  while ((entry = readdir(dir)) != NULL) {
    size_t len = strlen(entry->d_name);
    if (len <= 5 || len - 5 >= NAME_BYTES || strcmp(entry->d_name + len - 5, ".lang") != 0) continue;
    if (count == MAX_FIXTURES) {
      closedir(dir);
      return -1;
    }
    memcpy(names[count], entry->d_name, len - 5);
    names[count][len - 5] = '\0';
    count++;
  }
  closedir(dir);
  for (i = 0; i < sizeof example_rows / sizeof example_rows[0]; i++) {
    if (count == MAX_FIXTURES) return -1;
    snprintf(names[count++], NAME_BYTES, "%s", example_rows[i].row);
  }
  qsort(names, (size_t)count, sizeof names[0], by_name);
  return count;
}

/* A run fixture with the exit code CODE. Returns 1 if it passes. */
/* The environment of the run fixture NAME:  environ, but trash-home,
   append-log, timeout-bad and the ollama rows get a copy without
   XDG_DATA_HOME, OLLAMA_HOST and AGENT_LANG_OLLAMA_TIMEOUT_MS (the keys
   that can move a root or change a row). trash-home and append-log get
   HOME=CWD/build/fs/term/NAME/home, timeout-bad gets
   AGENT_LANG_OLLAMA_TIMEOUT_MS=2s, an ollama row gets
   OLLAMA_HOST=127.0.0.1:PORT (port 1 for ollama-refused and
   ollama-chat-down;  kickoff section 5: no test uses the real
   HOME or a real Ollama, and the runner does not call setenv), and
   ollama-timeout also gets AGENT_LANG_OLLAMA_TIMEOUT_MS=200 (S9). Returns
   NULL when the copy cannot be made. */
static char *const *fixture_env(const char *name) {
  static char extra[PATH_BYTES];
  static char slow[] = "AGENT_LANG_OLLAMA_TIMEOUT_MS=200";
  static char *env[MAX_ENV + 3];
  char cwd[PATH_BYTES];
  size_t n = 0;
  size_t i;
  size_t key;
  int home = strcmp(name, "trash-home") == 0 || strcmp(name, "append-log") == 0;
  int bad = strcmp(name, "timeout-bad") == 0;
  int refused = strcmp(name, "ollama-refused") == 0 || strcmp(name, "ollama-chat-down") == 0;
  int len;
  if (!home && !bad && strncmp(name, "ollama-", 7) != 0) return environ;
  if (home && getcwd(cwd, sizeof cwd) == NULL) return NULL;
  len = home  ? snprintf(extra, sizeof extra, "HOME=%s/build/fs/term/%s/home", cwd, name)
        : bad ? snprintf(extra, sizeof extra, "AGENT_LANG_OLLAMA_TIMEOUT_MS=2s")
              : snprintf(extra, sizeof extra, "OLLAMA_HOST=127.0.0.1:%u", refused ? 1u : mock_port);
  if (len < 0 || (size_t)len >= sizeof extra) return NULL;
  key = (size_t)(strchr(extra, '=') - extra) + 1u;
  for (i = 0; environ[i] != NULL && n < MAX_ENV; i++)
    if (strncmp(environ[i], extra, key) != 0 && strncmp(environ[i], "XDG_DATA_HOME=", 14) != 0
        && strncmp(environ[i], "OLLAMA_HOST=", 12) != 0 && strncmp(environ[i], "AGENT_LANG_OLLAMA_TIMEOUT_MS=", 29) != 0)
      env[n++] = environ[i];
  if (environ[i] != NULL) return NULL;
  env[n++] = extra;
  if (strcmp(name, "ollama-timeout") == 0) env[n++] = slow;
  env[n] = NULL;
  return env;
}

static int run_fixture(const char *name, int code) {
  static char want[TEXT_BYTES];
  static char got[TEXT_BYTES];
  static char args[TEXT_BYTES];
  char source[PATH_BYTES], exe[PATH_BYTES], in[PATH_BYTES], out[PATH_BYTES], err[PATH_BYTES], path[PATH_BYTES];
  char *argv[MAX_ARGS + 2];
  char *build[6];
  int argc = 1;
  int status;
  long want_len;
  long got_len;
  char *const *env;
  fixture_source(name, source, sizeof source);
  snprintf(exe, sizeof exe, "build/term/%s", name);
  snprintf(out, sizeof out, "build/term/%s.stdout", name);
  snprintf(err, sizeof err, "build/term/%s.stderr", name);
  build[0] = "build/langc";
  build[1] = "build";
  build[2] = source;
  build[3] = "-o";
  build[4] = exe;
  build[5] = NULL;
  status = run(build, "/dev/null", out, err, environ);
  if (status != 0) {
    printf("FAIL terminal %s: langc build exit %d (%s)\n", name, status, err);
    return 0;
  }
  snprintf(path, sizeof path, "test/term/%s.args", name);
  argv[0] = exe;
  if (slurp(path, args, sizeof args) > 0)
    argc += fixture_args(args, argv + argc, MAX_ARGS);
  argv[argc] = NULL;
  snprintf(in, sizeof in, "test/term/%s.in", name);
  if (!exists(in)) snprintf(in, sizeof in, "/dev/null");
  env = fixture_env(name);
  if (env == NULL) {
    printf("FAIL terminal %s: cannot make the environment\n", name);
    return 0;
  }
  status = run(argv, in, out, err, env);
  snprintf(path, sizeof path, "test/term/%s.out", name);
  want_len = slurp(path, want, sizeof want);
  got_len = slurp(out, got, sizeof got);
  if (want_len < 0) want_len = 0;
  if (status != code) {
    printf("FAIL terminal %s: want exit %d, got %d\n", name, code, status);
    return 0;
  }
  if (got_len != want_len || memcmp(got, want, (size_t)want_len) != 0) {
    printf("FAIL terminal %s: the output differs from %s\n", name, path);
    return 0;
  }
  snprintf(path, sizeof path, "test/term/%s.err", name);
  want_len = slurp(path, want, sizeof want);
  got_len = slurp(err, got, sizeof got);
  if (want_len > 0 && (got_len < want_len || memcmp(got, want, (size_t)want_len) != 0)) {
    printf("FAIL terminal %s: the standard error does not start with %s\n", name, path);
    return 0;
  }
  return 1;
}

/* A refusal fixture with the diagnostic code CODE. Returns 1 if it
   passes. */
static int refusal_fixture(const char *name, const char *code) {
  static char text[TEXT_BYTES];
  char source[PATH_BYTES], exe[PATH_BYTES], out[PATH_BYTES], err[PATH_BYTES], prefix[PATH_BYTES];
  char *build[6];
  int status;
  fixture_source(name, source, sizeof source);
  snprintf(exe, sizeof exe, "build/term/none/%s", name);
  snprintf(out, sizeof out, "build/term/%s.stdout", name);
  snprintf(err, sizeof err, "build/term/%s.stderr", name);
  snprintf(prefix, sizeof prefix, "langc: %s: ", code);
  build[0] = "build/langc";
  build[1] = "build";
  build[2] = source;
  build[3] = "-o";
  build[4] = exe;
  build[5] = NULL;
  status = run(build, "/dev/null", out, err, environ);
  slurp(err, text, sizeof text);
  if (status != 1 || strncmp(text, prefix, strlen(prefix)) != 0) {
    printf("FAIL terminal %s: want exit 1 and %s, got exit %d and %.80s\n", name, code, status, text);
    return 0;
  }
  return 1;
}

int main(void) {
  static char code[NAME_BYTES];
  char path[PATH_BYTES];
  char *clean[] = {"/bin/rm", "-rf", "build/term", NULL};
  char *clean_fs[] = {"/bin/rm", "-rf", "build/fs/term", NULL};
  /* A write to a closed socket or pipe gives EPIPE, not the signal (S7
     Q17 (a)). */
  signal(SIGPIPE, SIG_IGN);
  int count;
  int failed = 0;
  int i;
  int fd;
  pid_t child = -1;
  if (run(clean, "/dev/null", "/dev/null", "/dev/null", environ) != 0 || mkdir("build/term", 0755) != 0) {
    printf("FAIL terminal: cannot make build/term\n");
    return 1;
  }
  if (run(clean_fs, "/dev/null", "/dev/null", "/dev/null", environ) != 0 || (mkdir("build/fs", 0755) != 0 && errno != EEXIST)
      || mkdir("build/fs/term", 0755) != 0) {
    printf("FAIL terminal: cannot make build/fs/term\n");
    return 1;
  }
  count = fixtures();
  if (count < 0) {
    printf("FAIL terminal: cannot read test/term\n");
    return 1;
  }
  /* The mock (S7 Q12 (a)):  listen before the fork, thus the port is known
     to each ollama row. No exit path below leaves the child alive
     (kickoff section 5). */
  fd = mock_listen(&mock_port);
  if (fd >= 0) {
    fflush(NULL);
    child = fork();
  }
  if (child == 0) {
    mock_serve(fd, mock_port);
    _exit(0);
  }
  if (fd >= 0) close(fd);
  if (child < 0) {
    printf("FAIL terminal: cannot start the ollama mock: %s\n", strerror(errno));
    return 1;
  }
  for (i = 0; i < count; i++) {
    long len;
    snprintf(path, sizeof path, "test/term/%s.code", names[i]);
    len = slurp(path, code, sizeof code);
    if (len > 0 && code[len - 1] == '\n') code[len - 1] = '\0';
    if (len <= 0) {
      printf("FAIL terminal %s: no %s\n", names[i], path);
      failed++;
    } else if (code[0] >= '0' && code[0] <= '9') {
      failed += !fs_tree(names[i]) || !run_fixture(names[i], atoi(code));
    } else {
      failed += !refusal_fixture(names[i], code);
    }
  }
  kill(child, SIGTERM);
  waitpid(child, NULL, 0);
  printf("terminal: %d checked, %d failed\n", count, failed);
  return failed != 0 || count == 0;
}
