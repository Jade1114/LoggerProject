#pragma once

#include <stdarg.h>
#include <stdbool.h>
#include <types.h>

// 日志级别
typedef enum {
    LOG_DEBUG,
    LOG_INFO,
    LOG_WARNING,
    LOG_ERROR,
    LOG_FATAL
} LogLevel;

/**
 * 初始化日志模块
 * @param logFilePath 指定日志文件的路径，如果为NULL，日志将输出到标准输出
 * @return 成功就返回true，否则false
 */
bool logger_init(const char *logFilePath);

/**
 * 终止日志模块
 */
void logger_close(void);
// (void) 表示明确不接受任何参数， 在c23标准之前，存在空参与void的区别
// ,在这种情况下，你传了多余的参数，编译器却“保持沉默”。这会导致参数被压入栈中，可能引起栈溢出或程序崩溃，而你很难定位错误。

/**
 * 写日志
 * @param level 日志级别
 * @param format 日记信息的格式化字符串，类似于printf
 * @param ... 可变参数列表，提供格式化字符串的数据
 */
void log_message(LogLevel level, const char *format, ...);

/**
 * 设置当前的日志级别
 * @param level 新的日志级别
 */
void set_log_level(LogLevel level);
