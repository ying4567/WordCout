#include <stdio.h>
#include <ctype.h>
#include <string.h>

int main(int argc, char *argv[]) {
    // 检查命令行参数是否正确
    if (argc != 3) {
        printf("用法: %s [-c|-w] 文件名\n", argv[0]);
        return 1;
    }

    // 打开文件
    FILE *fp = fopen(argv[2], "r");
    if (fp == NULL) {
        perror("打开文件失败");
        return 1;
    }

    int count = 0;
    int ch;
    int in_word = 0; // 标记当前是否在单词中

    if (strcmp(argv[1], "-c") == 0) {
        // 统计字符数（包含空格、制表符、换行符）
        while ((ch = fgetc(fp)) != EOF) {
            count++;
        }
        printf("字符数：%d\n", count);
    } else if (strcmp(argv[1], "-w") == 0) {
        // 统计单词数（空格或逗号分隔）
        while ((ch = fgetc(fp)) != EOF) {
            if (isspace(ch) || ch == ',') {
                in_word = 0;
            } else if (!in_word) {
                in_word = 1;
                count++;
            }
        }
        printf("单词数：%d\n", count);
    } else {
        printf("无效参数！请使用 -c 或 -w\n");
        fclose(fp);
        return 1;
    }

    fclose(fp);
    return 0;
}
