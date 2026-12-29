#include "common.h"
#include <stdarg.h>
#include <sys/un.h>

extern const unsigned char embedded_ksud_start[];
extern const unsigned char embedded_ksud_end[];
extern const unsigned char embedded_su_start[];
extern const unsigned char embedded_su_end[];

#define KSUD_DEFAULT_DST "/data/local/tmp/ksud"
#define KSUD_DEFAULT_LOG "/data/local/tmp/ksud.preload.log"
#define SU_DEFAULT_DST "/data/local/tmp/su"
#define SU_DEFAULT_LOG "/data/local/tmp/su.log"
#define SU_DEFAULT_SOCK "/data/local/tmp/temp_su.sock"

static char ksud_dst_path[320] = KSUD_DEFAULT_DST;
static char ksud_log_path[320] = KSUD_DEFAULT_LOG;
static char ksud_package_name[160] = "me.weishu.kernelsu";
static int ksud_use_late_load = 1;
static int ksud_allow_shell = 1;
static int ksud_skip_write = 0;
static int ksud_stage_early = 0;
static int ksud_config_ready = 0;

static int tmp_path_ok(const char *path) {
  return path && strncmp(path, "/data/local/tmp/", 16) == 0 &&
         strlen(path) < sizeof(ksud_dst_path);
}

static int env_enabled(const char *name, int default_value) {
  const char *value = getenv(name);
  if (!value || !value[0]) {
    return default_value;
  }
  return strcmp(value, "0") != 0 && strcasecmp(value, "false") != 0 &&
         strcasecmp(value, "no") != 0;
}

static void set_ksud_log_path_from_dst(void) {
  size_t dst_len = strlen(ksud_dst_path);
  if (dst_len + 4 < sizeof(ksud_log_path)) {
    memcpy(ksud_log_path, ksud_dst_path, dst_len);
    memcpy(ksud_log_path + dst_len, ".log", 5);
  }
}

void prepare_ksud_status_log(void) {
  if (ksud_config_ready) {
    return;
  }

  const char *dst = getenv("KSUD_DST");
  if (tmp_path_ok(dst)) {
    snprintf(ksud_dst_path, sizeof(ksud_dst_path), "%s", dst);
  }

  set_ksud_log_path_from_dst();
  const char *configured_log = getenv("KSUD_LOG");
  if (tmp_path_ok(configured_log) &&
      strlen(configured_log) < sizeof(ksud_log_path)) {
    snprintf(ksud_log_path, sizeof(ksud_log_path), "%s", configured_log);
  }

  ksud_use_late_load = env_enabled("KSUD_LATE_LOAD", 1);
  ksud_allow_shell = env_enabled("KSUD_ALLOW_SHELL", 1);
  ksud_skip_write = env_enabled("KSUD_SKIP_WRITE", 0);
  ksud_stage_early = env_enabled("KSUD_STAGE_EARLY", 0);
  const char *package = getenv("KSUD_PACKAGE");
  if (package && package[0] && strlen(package) < sizeof(ksud_package_name)) {
    snprintf(ksud_package_name, sizeof(ksud_package_name), "%s", package);
  }

  ksud_config_ready = 1;
}

void ksud_status_note(const char *fmt, ...) {
  int fd = open(ksud_log_path, O_WRONLY | O_CREAT | O_APPEND | O_CLOEXEC,
                0644);
  if (fd < 0) {
    return;
  }
  (void)fchmod(fd, 0666);

  char buf[1536];
  int off = snprintf(buf, sizeof(buf), "pid=%d uid=%u euid=%u: ", getpid(),
                     getuid(), geteuid());
  if (off < 0) {
    close(fd);
    return;
  }
  if ((size_t)off >= sizeof(buf)) {
    off = (int)sizeof(buf) - 1;
  }

  va_list ap;
  va_start(ap, fmt);
  int n = vsnprintf(buf + off, sizeof(buf) - (size_t)off, fmt, ap);
  va_end(ap);
  if (n < 0) {
    close(fd);
    return;
  }
  size_t len = (size_t)off + (size_t)n;
  if (len >= sizeof(buf)) {
    len = sizeof(buf) - 1;
    buf[len++] = '\n';
  }
  const char *p = buf;
  while (len) {
    ssize_t wrote = write(fd, p, len);
    if (wrote < 0 && errno == EINTR) {
      continue;
    }
    if (wrote <= 0) {
      break;
    }
    p += wrote;
    len -= (size_t)wrote;
  }
  close(fd);
}

static int write_full(int fd, const void *buf, size_t len) {
  const unsigned char *p = buf;
  while (len) {
    ssize_t n = write(fd, p, len);
    if (n < 0 && errno == EINTR) {
      continue;
    }
    if (n <= 0) {
      return 0;
    }
    p += n;
    len -= (size_t)n;
  }
  return 1;
}

static int try_chcon(const char *path) {
  pid_t pid = fork();
  if (pid == 0) {
    unsetenv("LD_PRELOAD");
    execl("/system/bin/chcon", "chcon", "u:object_r:system_file:s0",
          path, (char *)NULL);
    _exit(127);
  }
  if (pid > 0) {
    int status = 0;
    pid_t waited;
    do {
      waited = waitpid(pid, &status, 0);
    } while (waited < 0 && errno == EINTR);
    if (waited != pid) {
      return 0;
    }
    return WIFEXITED(status) && WEXITSTATUS(status) == 0;
  }
  return 0;
}

static int write_embedded_ksud_file(const char *dir, const char *dst) {
  char tmp[256];
  snprintf(tmp, sizeof(tmp), "%s/.ksud.new.%d", dir, getpid());
  unlink(tmp);

  size_t size = (size_t)(embedded_ksud_end - embedded_ksud_start);
  ksud_status_note("write begin dst=%s tmp=%s bytes=%zu\n", dst, tmp, size);
  int fd = open(tmp, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0755);
  if (fd < 0) {
    ksud_status_note("write open failed tmp=%s errno=%d\n", tmp, errno);
    pr_error("embedded ksud open %s failed errno=%d\n", tmp, errno);
    return 0;
  }
  int ok = write_full(fd, embedded_ksud_start, size);
  int saved_errno = errno;
  if (ok) {
    fchown(fd, 0, 0);
    ok = fchmod(fd, 0755) == 0;
    saved_errno = errno;
  }
  if (close(fd) != 0 && ok) {
    ok = 0;
    saved_errno = errno;
  }
  if (!ok) {
    ksud_status_note("write/chown/chmod failed tmp=%s errno=%d\n", tmp, saved_errno);
    pr_error("embedded ksud write/chown/chmod %s failed errno=%d\n", tmp, saved_errno);
    unlink(tmp);
    errno = saved_errno;
    return 0;
  }

  int tmp_chcon_ok = try_chcon(tmp);
  ksud_status_note("chcon tmp path=%s ok=%d errno=%d\n", tmp, tmp_chcon_ok,
                   errno);
  if (rename(tmp, dst) != 0) {
    saved_errno = errno;
    ksud_status_note("rename failed tmp=%s dst=%s errno=%d\n", tmp, dst,
                     saved_errno);
    pr_error("embedded ksud rename %s -> %s failed errno=%d\n", tmp, dst, saved_errno);
    unlink(tmp);
    errno = saved_errno;
    return 0;
  }
  int dst_chcon_ok = try_chcon(dst);
  ksud_status_note("chcon dst path=%s ok=%d errno=%d\n", dst, dst_chcon_ok,
                   errno);
  ksud_status_note("write complete dst=%s bytes=%zu\n", dst, size);
  pr_success("embedded ksud wrote %zu bytes to %s\n", size, dst);
  return 1;
}

static pid_t start_ksud_late_load(const char *path, int use_late_load,
                                  int allow_shell, const char *package) {
  int exec_pipe[2] = {-1, -1};
  if (pipe2(exec_pipe, O_CLOEXEC) != 0) {
    ksud_status_note("exec status pipe failed errno=%d\n", errno);
    return -1;
  }

  pid_t pid = fork();
  if (pid == 0) {
    close(exec_pipe[0]);
    setsid();
    int null_fd = open("/dev/null", O_RDONLY | O_CLOEXEC);
    if (null_fd >= 0) {
      dup2(null_fd, STDIN_FILENO);
    }

    int log_fd = open(ksud_log_path, O_WRONLY | O_CREAT | O_APPEND | O_CLOEXEC,
                      0644);
    if (log_fd >= 0) {
      dup2(log_fd, STDOUT_FILENO);
      dup2(log_fd, STDERR_FILENO);
      if (log_fd > STDERR_FILENO) {
        close(log_fd);
      }
    }

    if (use_late_load) {
      setenv("KSU_LATE_LOAD", "1", 1);
      if (allow_shell) {
        if (package && package[0]) {
          execl(path, "ksud", "late-load", "--allow-shell", "--package-name",
                package, (char *)NULL);
        }
        execl(path, "ksud", "late-load", "--allow-shell", (char *)NULL);
      } else if (package && package[0]) {
        execl(path, "ksud", "late-load", "--package-name", package,
              (char *)NULL);
      } else {
        execl(path, "ksud", "late-load", (char *)NULL);
      }
    } else {
      execl(path, "ksud", "--daemon", (char *)NULL);
    }
    int saved_errno = errno;
    (void)write(exec_pipe[1], &saved_errno, sizeof(saved_errno));
    _exit(127);
  }

  close(exec_pipe[1]);
  if (pid <= 0) {
    close(exec_pipe[0]);
    return pid;
  }

  int exec_errno = 0;
  ssize_t result;
  do {
    result = read(exec_pipe[0], &exec_errno, sizeof(exec_errno));
  } while (result < 0 && errno == EINTR);
  close(exec_pipe[0]);
  if (result == (ssize_t)sizeof(exec_errno)) {
    errno = exec_errno;
    ksud_status_note("ksud exec failed pid=%d errno=%d\n", pid, exec_errno);
    return -1;
  }
  if (result < 0) {
    ksud_status_note("ksud exec status read failed pid=%d errno=%d\n", pid,
                     errno);
    return -1;
  }

  return pid;
}

int install_embedded_ksud(void) {
  const char *dst = ksud_dst_path;
  const char *dir = "/data/local/tmp";
  if (strncmp(dst, "/data/local/tmp/", 16) != 0) {
    ksud_status_note("invalid dst=%s\n", dst);
    errno = EINVAL;
    return 0;
  }

  const char *package = ksud_package_name[0] ? ksud_package_name : NULL;
  ksud_status_note("install begin dst=%s late_load=%d allow_shell=%d skip_write=%d package=%s\n",
                   dst, ksud_use_late_load, ksud_allow_shell, ksud_skip_write,
                   package ? package : "(none)");
  pr_info("embedded ksud install begin dst=%s late_load=%d allow_shell=%d skip_write=%d package=%s\n",
          dst, ksud_use_late_load, ksud_allow_shell, ksud_skip_write,
          package ? package : "(none)");

  if (ksud_skip_write) {
    if (access(dst, X_OK) != 0) {
      int saved_errno = errno;
      ksud_status_note("skip-write path not executable dst=%s errno=%d\n", dst,
                       saved_errno);
      pr_error("embedded ksud skip-write path not executable dst=%s errno=%d\n",
               dst, saved_errno);
      errno = saved_errno;
      return 0;
    }
    ksud_status_note("skip-write using existing dst=%s\n", dst);
  } else if (!write_embedded_ksud_file(dir, dst)) {
    ksud_status_note("file install failed errno=%d dst=%s\n", errno, dst);
    return 0;
  }

  pid_t pid = start_ksud_late_load(dst, ksud_use_late_load, ksud_allow_shell,
                                   package);
  if (pid <= 0) {
    ksud_status_note("launch failed pid=%d errno=%d dst=%s\n", pid, errno,
                     dst);
    return 0;
  }

  ksud_status_note("launch complete pid=%d mode=%s dst=%s\n", pid,
                   ksud_use_late_load ? "late-load" : "daemon", dst);
  pr_success("embedded ksud daemon started pid=%d path=%s\n", pid, dst);
  return 1;
}

/* Write the embedded su_daemon PIE atomically to /data/local/tmp/su.
 * Non-fatal on failure so the ksud path is never aborted by su issues. */
static int write_embedded_su_file(const char *dst) {
  char tmp[256];
  snprintf(tmp, sizeof(tmp), "/data/local/tmp/.su.new.%d", (int)getpid());
  unlink(tmp);

  size_t size = (size_t)(embedded_su_end - embedded_su_start);
  ksud_status_note("su write begin dst=%s tmp=%s bytes=%zu\n", dst, tmp, size);
  int fd = open(tmp, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0755);
  if (fd < 0) {
    ksud_status_note("su write open failed tmp=%s errno=%d\n", tmp, errno);
    return 0;
  }
  int ok = write_full(fd, embedded_su_start, size);
  int saved_errno = errno;
  if (ok) {
    fchown(fd, 0, 0);
    ok = fchmod(fd, 0755) == 0;
    saved_errno = errno;
  }
  if (close(fd) != 0 && ok) {
    ok = 0;
    saved_errno = errno;
  }
  if (!ok) {
    ksud_status_note("su write/chmod failed tmp=%s errno=%d\n", tmp,
                     saved_errno);
    unlink(tmp);
    errno = saved_errno;
    return 0;
  }
  if (rename(tmp, dst) != 0) {
    saved_errno = errno;
    ksud_status_note("su rename failed tmp=%s dst=%s errno=%d\n", tmp, dst,
                     saved_errno);
    unlink(tmp);
    errno = saved_errno;
    return 0;
  }
  int chcon_ok = try_chcon(dst);
  ksud_status_note("su write complete dst=%s bytes=%zu chcon=%d\n", dst, size,
                   chcon_ok);
  return 1;
}

/* Move a process to the cgroup v2 root so init's adbd service Reap
 * (KillProcessGroup on /sys/fs/cgroup/uid_0/pid_<adbd>) cannot SIGKILL it.
 * Best effort: non-fatal, returns 1 on success and 0 otherwise. */
static int move_pid_to_root_cgroup(pid_t pid) {
  if (pid <= 0) {
    return 0;
  }
  int fd = open("/sys/fs/cgroup/cgroup.procs", O_WRONLY | O_CLOEXEC);
  if (fd < 0) {
    return 0;
  }
  char buf[32];
  int len = snprintf(buf, sizeof(buf), "%d\n", (int)pid);
  int ok = write_full(fd, buf, (size_t)len);
  int saved_errno = errno;
  close(fd);
  errno = saved_errno;
  return ok;
}

static pid_t start_su_daemon(const char *path) {
  pid_t pid = fork();
  if (pid == 0) {
    setsid();
    prctl(PR_SET_PDEATHSIG, 0);
    int null_fd = open("/dev/null", O_RDONLY);
    if (null_fd >= 0) {
      dup2(null_fd, STDIN_FILENO);
      if (null_fd > STDERR_FILENO) {
        close(null_fd);
      }
    }
    int log_fd = open(SU_DEFAULT_LOG, O_WRONLY | O_CREAT | O_APPEND, 0666);
    if (log_fd >= 0) {
      dup2(log_fd, STDOUT_FILENO);
      dup2(log_fd, STDERR_FILENO);
      if (log_fd > STDERR_FILENO) {
        close(log_fd);
      }
    }
    /* Drop every inherited fd (CLOEXEC reclaim fds, pipes, etc.). */
    for (int fd = 3; fd < 1024; fd++) {
      close(fd);
    }
    execl(path, "su", "--daemon", (char *)NULL);
    _exit(127);
  }
  return pid;
}

static int probe_su_daemon(void) {
  for (int i = 0; i < 40; i++) {
    struct stat st;
    if (stat(SU_DEFAULT_SOCK, &st) == 0 && S_ISSOCK(st.st_mode)) {
      int s = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);
      if (s >= 0) {
        struct sockaddr_un sun;
        memset(&sun, 0, sizeof(sun));
        sun.sun_family = AF_UNIX;
        snprintf(sun.sun_path, sizeof(sun.sun_path), "%s", SU_DEFAULT_SOCK);
        int rc = connect(s, (struct sockaddr *)&sun, sizeof(sun));
        int saved_errno = errno;
        close(s);
        errno = saved_errno;
        if (rc == 0) {
          return 1;
        }
      }
    }
    usleep(50000);
  }
  return 0;
}

int install_embedded_su(pid_t *daemon_pid) {
  if (daemon_pid) {
    *daemon_pid = -1;
  }
  const char *dst = SU_DEFAULT_DST;
  ksud_status_note("su install begin dst=%s\n", dst);
  if (!write_embedded_su_file(dst)) {
    ksud_status_note("su file install failed errno=%d dst=%s\n", errno, dst);
    return 0;
  }

  pid_t pid = start_su_daemon(dst);
  int fork_errno = errno;
  if (pid < 0) {
    ksud_status_note("su daemon fork failed errno=%d\n", fork_errno);
    errno = fork_errno;
    return 0;
  }
  if (daemon_pid) {
    *daemon_pid = pid;
  }
  int cg_daemon = move_pid_to_root_cgroup(pid);
  pid_t keeper_pid = g_reclaim_keeper_pid;
  int cg_keeper = move_pid_to_root_cgroup(keeper_pid);
  ksud_status_note("su daemon cgroup move daemon=%d ok=%d keeper=%d ok=%d\n",
                   (int)pid, cg_daemon, (int)keeper_pid, cg_keeper);
  int ok = probe_su_daemon();
  ksud_status_note("su daemon ready ok=%d pid=%d\n", ok, (int)pid);
  return ok;
}

__attribute__((constructor)) static void load(void) {
  static int started;
  if (started) {
    return;
  }
  started = 1;

  prepare_ksud_status_log();
  ksud_status_note("preload config dst=%s log=%s late_load=%d allow_shell=%d skip_write=%d stage_early=%d package=%s\n",
                   ksud_dst_path, ksud_log_path, ksud_use_late_load,
                   ksud_allow_shell, ksud_skip_write, ksud_stage_early,
                   ksud_package_name[0] ? ksud_package_name : "(none)");

  unsetenv("LD_PRELOAD");

  if (ksud_stage_early) {
    int stage_ok = write_embedded_ksud_file("/data/local/tmp", ksud_dst_path);
    ksud_status_note("early stage result ok=%d errno=%d dst=%s\n", stage_ok,
                     errno, ksud_dst_path);
    pr_info("embedded ksud early stage ok=%d errno=%d dst=%s\n", stage_ok,
            errno, ksud_dst_path);
    if (stage_ok) {
      ksud_skip_write = 1;
    }
  }

  char *argv[2] = {
    "preload.so",
    NULL,
  };

  pr_success("preload starting pid=%d\n", getpid());
  run_exploit(1, argv);
}
