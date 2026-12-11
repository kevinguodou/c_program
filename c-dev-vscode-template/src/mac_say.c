#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("用法:\n  %s \"你要播放的文本\"\n", argv[0]);
        return 1;
    }

    // 提取用户输入的文本
    const char *text = argv[1];

    // 在 C 语言中，最简单的调用系统自带功能的方法是拼装 shell 命令
    // Mac 自带了一个名为 `say` 的命令行工具
    // 我们准备一个足够大的字符串数组来存放拼装后的命令
    char command[2048];
    
    // 把文本拼接到命令中，格式为：say "文本"
    // 注意：实际商业项目中需要处理引号转义防止注入，这里做简单演示
    snprintf(command, sizeof(command), "say \"%s\"", text);

    printf(">> 正在调用系统语音朗读: %s\n", text);
    
    // system() 函数会挂起当前 C 程序，把 command 交给操作系统的 shell 去执行
    // 等到系统读完文本后，才继续往下走
    int ret = system(command);
    
    if (ret == 0) {
        printf(">> 播放完成！\n");
    } else {
        printf(">> 播放失败，错误码: %d\n", ret);
    }

    return 0;
}
