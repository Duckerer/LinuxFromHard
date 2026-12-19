#include "lfhlibc.h"

#define MAX_ARG 32
#define MAX_LINE 512
#define MAX_CMD 8

static const char *search[] = { "/bin", "/usr/bin", "/sbin", "/usr/sbin", 0 };

static char *envp[] = {
    "PATH=/bin:/usr/bin:/sbin:/usr/sbin",
    "HOME=/root",
    "TERM=linux",
    0
};

struct cmd {
    char *argv[MAX_ARG];
    char *in;
    char *out;
    int append;
};

static void out(const char *s)
{
    long done = 0, len = (long)lfh_strlen(s);
    while (done < len) {
        long n = lfh_write(1, s + done, (size_t)(len - done));
        if (n <= 0) break;
        done += n;
    }
}

static int eq(const char *a, const char *b)
{
    return lfh_strcmp(a, b) == 0;
}

static void join(const char *dir, const char *name, char *o)
{
    lfh_memcpy(o, dir, lfh_strlen(dir) + 1);
    char *p = o + lfh_strlen(o);
    *p++ = '/';
    lfh_memcpy(p, name, lfh_strlen(name) + 1);
}

static void cmd_pwd(void)
{
    char buf[256];
    long n = lfh_getcwd(buf, sizeof(buf));
    if (n > 0) { out(buf); out("\r\n"); }
}

static void cmd_echo(char **av)
{
    for (int i = 1; av[i]; ++i) {
        if (i > 1) out(" ");
        out(av[i]);
    }
    out("\r\n");
}

static int child_builtin(struct cmd *c)
{
    if (eq(c->argv[0], "echo")) { cmd_echo(c->argv); return 1; }
    if (eq(c->argv[0], "pwd")) { cmd_pwd(); return 1; }
    if (eq(c->argv[0], "cd")) {
        lfh_chdir(c->argv[1] ? c->argv[1] : "/root");
        return 1;
    }
    return 0;
}

static void apply_redirect(struct cmd *c)
{
    if (c->in) {
        int fd = lfh_openat(AT_FDCWD, c->in, 0, 0644);
        if (fd >= 0 && fd != 0) { lfh_dup2(fd, 0); lfh_close(fd); }
    }
    if (c->out) {
        int flags = 1 | 64 | (c->append ? 1024 : 512);
        int fd = lfh_openat(AT_FDCWD, c->out, flags, 0644);
        if (fd >= 0 && fd != 1) { lfh_dup2(fd, 1); lfh_close(fd); }
    }
}

static void exec_external(struct cmd *c)
{
    char full[256];
    if (c->argv[0][0] == '/') {
        lfh_execve(c->argv[0], c->argv, envp);
    } else {
        for (int i = 0; search[i]; ++i) {
            join(search[i], c->argv[0], full);
            lfh_execve(full, c->argv, envp);
        }
    }
    out("lfh-sh: not found: ");
    out(c->argv[0]);
    out("\r\n");
}

static int parse_segment(char *p, struct cmd *c)
{
    lfh_memset(c, 0, sizeof(*c));
    int ac = 0;
    while (*p) {
        while (*p == ' ' || *p == '\t') ++p;
        if (!*p) break;
        if (*p == '<') {
            ++p;
            while (*p == ' ' || *p == '\t') ++p;
            c->in = p;
        } else if (*p == '>') {
            ++p;
            if (*p == '>') { c->append = 1; ++p; }
            while (*p == ' ' || *p == '\t') ++p;
            c->out = p;
        } else {
            if (ac < MAX_ARG - 1) c->argv[ac++] = p;
        }
        while (*p && *p != ' ' && *p != '\t') ++p;
        if (*p) *p++ = 0;
    }
    c->argv[ac] = 0;
    return ac;
}

static void run_pipeline(struct cmd *cmds, int n)
{
    int pipefd[MAX_CMD][2];
    long pids[MAX_CMD];
    int prev = -1;

    for (int i = 0; i < n; ++i) {
        if (i < n - 1 && lfh_pipe2(pipefd[i], O_CLOEXEC) < 0) {
            out("lfh-sh: pipe failed\r\n");
            if (prev >= 0) lfh_close(prev);
            return;
        }

        long pid = lfh_fork();
        if (pid == 0) {
            if (prev >= 0) {
                lfh_dup2(prev, 0);
                lfh_close(prev);
            }
            if (i < n - 1) {
                lfh_dup2(pipefd[i][1], 1);
                lfh_close(pipefd[i][0]);
                lfh_close(pipefd[i][1]);
            }
            apply_redirect(&cmds[i]);
            if (!child_builtin(&cmds[i]))
                exec_external(&cmds[i]);
            lfh_exit(0);
        }
        pids[i] = pid;

        if (prev >= 0) lfh_close(prev);
        if (i < n - 1) {
            lfh_close(pipefd[i][1]);
            prev = pipefd[i][0];
        }
    }
    if (prev >= 0) lfh_close(prev);

    int status = 0;
    for (int i = 0; i < n; ++i)
        lfh_wait4_eintr(pids[i], &status, 0, 0);
}

int main(void)
{
    char line[MAX_LINE];
    char copy[MAX_LINE];
    struct cmd cmds[MAX_CMD];

    for (;;) {
        out("lfh-sh# ");
        int n = 0;
        for (;;) {
            char c;
            long r = lfh_read_eintr(0, &c, 1);
            if (r <= 0) return 0;
            if (c == '\n') { line[n] = 0; break; }
            if (c == '\r') continue;
            if (n < MAX_LINE - 1) line[n++] = c;
        }

        lfh_memcpy(copy, line, lfh_strlen(line) + 1);

        int nc = 0;
        char *p = copy;
        while (*p && nc < MAX_CMD) {
            char *seg = p;
            while (*p && *p != '|') ++p;
            if (*p == '|') { *p = 0; ++p; }
            parse_segment(seg, &cmds[nc]);
            ++nc;
        }
        if (nc == 0 || !cmds[0].argv[0]) continue;

        if (nc == 1 && !cmds[0].in && !cmds[0].out) {
            if (eq(cmds[0].argv[0], "exit")) return 0;
        }
        run_pipeline(cmds, nc);
    }
    return 0;
}
