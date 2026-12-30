/* Only on a fresh ext4 root. Commit by replacing ourselves with slopinit. */
#include <errno.h>
#include <pwd.h>
#include <stdio.h>
#include <string.h>
#include <sys/reboot.h>
#include <sys/wait.h>
#include <unistd.h>

/* Says why the setup cannot go on. */
static int failed(const char *why)
{
    (void)fprintf(stderr, "Setup cannot go on: %s\n", why);
    return -1;
}

/* 0: the program did it. 1: it refused, and has said why. -1: it did not run, or not to its end. */
static int run(char *const args[])
{
    int status;
    pid_t pid = fork();
    if (pid < 0)
        return -1;
    if (!pid) {
        execve(args[0], args, (char *[]){NULL});
        _exit(127);
    }
    if (waitpid(pid, &status, 0) != pid || !WIFEXITED(status) || WEXITSTATUS(status) == 127)
        return -1;
    return WEXITSTATUS(status) != 0;
}

/* Reads a line. 0: it is in `line`. 1: it is too long or has a zero byte. -1: no more input. */
static int read_answer(char *line, size_t size)
{
    size_t length = 0;
    int bad = 0;
    for (;;) {
        char c;
        if (read(0, &c, 1) != 1)
            return -1;
        if (c == '\n')
            break;
        if (!c || length == size - 1)
            bad = 1;
        else
            line[length++] = c;
    }
    line[length] = '\0';
    return bad;
}

/* The rule for names is slopuser's: it decides, and here it is only told. */
static int make_user(char *name, size_t size)
{
    for (;;) {
        /* The account of an earlier try, also of an `add` that failed after it was made. */
        errno = 0;
        struct passwd *existing = getpwuid(1000);
        if (existing) {
            if (strlen(existing->pw_name) >= size)
                return failed("the name of user 1000 is too long");
            strcpy(name, existing->pw_name);
            return 0;
        }
        if (errno)
            return failed("the list of accounts cannot be read");
        if (fprintf(stderr, "Your user name can have letters, digits, '.', '_' and '-', but no '.' or '-' "
                    "at the start.\nSlopinux setup - new username: ") < 0)
            return -1;
        int answer = read_answer(name, size);
        if (answer < 0)
            return failed("there was no answer");
        if (answer || !name[0]) {
            if (fprintf(stderr, "%s\n", answer ? "This name cannot be used." : "The name is empty.") < 0)
                return -1;
            continue;
        }
        int refused = run((char *[]){"/bin/slopuser", "add", name, NULL});
        if (refused < 0)
            return failed("/bin/slopuser did not run");
        if (!refused)
            return 0;
        if (fprintf(stderr, "The user was not added. Choose another name.\n") < 0)
            return -1;
    }
}

static int set_password(char *name)
{
    for (;;) {
        char enter[2];
        if (fprintf(stderr, "Set password for %s\n", name) < 0)
            return -1;
        int refused = run((char *[]){"/bin/passwd", name, NULL});
        if (refused < 0)
            return failed("/bin/passwd did not run");
        if (!refused)
            return 0;
        /* passwd fails also when nobody can answer. Reading here ends the setup then. */
        if (fprintf(stderr, "The password was not set. Press Enter to try again: ") < 0)
            return -1;
        if (read_answer(enter, sizeof enter) < 0)
            return failed("there was no answer");
    }
}

static int setup(void)
{
    char name[257];     /* the longest name that slopuser takes */
    if (make_user(name, sizeof name) || set_password(name) || set_password("root"))
        return -1;
    sync();
    if (rename("/bin/slopinit", "/init"))
        return failed("/bin/slopinit cannot become /init");
    sync();
    (void)execve("/init", (char *[]){"/init", NULL}, (char *[]){NULL});
    return failed("/init did not start");
}

int main(void)
{
    if (getpid() != 1)
        return 1;
    if (setup() < 0)
        (void)fprintf(stderr, "Setup failed. Powering off; retry on next boot.\n");
    sync();
    if (slop_reboot(SLOP_REBOOT_POWER_OFF) < 0)
        (void)fprintf(stderr, "Poweroff failed\n");
    for (;;)
        sleep(60);
}
