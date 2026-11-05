/* The main of a console program (S5 Q8 (a)). langc build compiles this
   unit with the front end, the driver, the domain text and the program
   text. At the start it checks the program again, then runs main.
   Exit 0: main gives ret. Exit 1: a run time refusal, with the diagnostic
   on stderr. */
#define _POSIX_C_SOURCE 200809L
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

#include "front/check.h"
#include "front/front.h"
#include "runtime/driver.h"

#define ARENA_LIMIT_BYTES ((size_t)1 << 30)

/* build.c gives the program text as one more unit. */
extern const unsigned char program_source[];
extern const size_t program_source_len;

/* The trash root (S6 Q6 and Q7 (a)): HOME/.Trash on macOS; on another
   system XDG_DATA_HOME/Trash, else HOME/.local/share/Trash. NULL with no
   HOME or a path longer than SIZE. */
static const char *trash_root(char *buf, size_t size) {
  const char *home = getenv("HOME");
  int len = -1;
#ifdef __APPLE__
  len = home == NULL ? -1 : snprintf(buf, size, "%s/.Trash", home);
#else
  const char *data = getenv("XDG_DATA_HOME");
  len = data != NULL && data[0] != '\0' ? snprintf(buf, size, "%s/Trash", data)
      : home == NULL ? -1 : snprintf(buf, size, "%s/.local/share/Trash", home);
#endif
  return len < 0 || (size_t)len >= size ? NULL : buf;
}

/* The fsq action log (S9 R1 (a)): HOME/.local/state/fsq/actions.log.
   NULL with no HOME or a path longer than SIZE. */
static const char *action_log(char *buf, size_t size) {
  const char *home = getenv("HOME");
  int len = home == NULL ? -1 : snprintf(buf, size, "%s/.local/state/fsq/actions.log", home);
  return len < 0 || (size_t)len >= size ? NULL : buf;
}

#define OLLAMA_TIMEOUT_DEFAULT_MS 300000u
#define OLLAMA_TIMEOUT_MAX_MS 86400000u

/* AGENT_LANG_OLLAMA_TIMEOUT_MS (O-S9-4 (a)) into *OUT: not set gives
   300000 (an empty value is no value, as S7 Q15), 0 gives no timeout.
   Gives 0 for a value that is not a decimal from 0 to 86400000. */
static int ollama_timeout(const char *text, uint32_t *out) {
  uint64_t value = 0;
  size_t i = 0;
  if (text == NULL || text[0] == '\0') {
    *out = OLLAMA_TIMEOUT_DEFAULT_MS;
    return 1;
  }
  while (text[i] >= '0' && text[i] <= '9' && value <= OLLAMA_TIMEOUT_MAX_MS) {
    value = value * 10u + (uint64_t)(text[i] - '0');
    i++;
  }
  *out = (uint32_t)value;
  return text[i] == '\0' && value <= OLLAMA_TIMEOUT_MAX_MS;
}

int main(int argc, char **argv) {
  Diag diag;
  Arena arena;
  DeclList decls;
  Machine machine;
  uint32_t index = 0;
  int status = 1;
  static char root[4096];
  static char log_buf[4096];
#ifdef __APPLE__
  IoEnv env = {EVAL_FUEL_STEPS, NULL, NULL, 0, NULL, NULL, TRASH_MACOS, 0, NULL, 0, -1, NULL};
#else
  IoEnv env = {EVAL_FUEL_STEPS, NULL, NULL, 0, NULL, NULL, TRASH_XDG, 0, NULL, 0, -1, NULL};
#endif
  const char *ollama_host = getenv("OLLAMA_HOST");
  const char *timeout = getenv("AGENT_LANG_OLLAMA_TIMEOUT_MS");
  env.in = stdin;
  env.out = stdout;
  env.argc = argc;
  env.argv = argv;
  env.trash_root = trash_root(root, sizeof root);
  /* S7 Q4 and Q15 (a): an empty value is no value. */
  env.ollama_host = ollama_host != NULL && ollama_host[0] != '\0' ? ollama_host : NULL;
  env.log_path = action_log(log_buf, sizeof log_buf);
  signal(SIGPIPE, SIG_IGN);
  diag_init(&diag);
  if (!ollama_timeout(timeout, &env.ollama_timeout_ms)) {
    diag_fail(&diag, "IO_ENV", "AGENT_LANG_OLLAMA_TIMEOUT_MS", "the value is not a decimal from 0 to 86400000");
    diag_print(&diag, stderr);
    return 1;
  }
  arena_init(&arena, ARENA_LIMIT_BYTES);
  if (front_load(&arena, "main", (const char *)program_source, program_source_len, &decls, &diag)
      && check_program(&arena, &decls, &machine, &diag) && io_main(&machine, &index))
    status = io_run(&machine, def_value(&machine, index), &env);
  if (status != 0) diag_print(&diag, stderr);
  arena_release(&arena);
  return status;
}
