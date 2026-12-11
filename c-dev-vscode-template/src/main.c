#include <stdio.h>
#include <string.h>

#include "greeting.h"

/* 每个命令对应一个处理函数，返回值作为程序的退出码 */
typedef int (*command_fn)(void);

struct command {
    const char *name;        /* 命令行里输入的名字，如 "greet" */
    command_fn fn;           /* 要调用的函数 */
    const char *description; /* help 中显示的说明 */
};

static int cmd_greet(void);
static int cmd_help(void);

/* 命令表：新增命令只需写一个函数并在这里加一行 */
static const struct command commands[] = {
    {"greet", cmd_greet, "打印问候语"},
    {"help", cmd_help, "显示所有可用命令"},
};

static const size_t command_count = sizeof(commands) / sizeof(commands[0]);

static int cmd_greet(void) {
    printf("%s\n", greeting_message());
    return 0;
}

static int cmd_help(void) {
    printf("用法: c_app <命令>\n\n可用命令:\n");
    for (size_t i = 0; i < command_count; i++) {
        printf("  %-8s %s\n", commands[i].name, commands[i].description);
    }
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        cmd_help();
        return 1;
    }

    for (size_t i = 0; i < command_count; i++) {
        if (strcmp(argv[1], commands[i].name) == 0) {
            return commands[i].fn();
        }
    }

    fprintf(stderr, "未知命令: %s\n\n", argv[1]);
    cmd_help();
    return 1;
}
