#ifndef RUNTIME_LOG_H_
#define RUNTIME_LOG_H_

#define LOG_VERBOSE     v
#define LOG_INFO        i
#define LOG_DEBUG       d
#define LOG_WARN        w
#define LOG_ERROR       e
#define LOG_CHAR        c

#define ___LOG_IS_ENABLE(level, name)   (log_tag_const_##level##_##name)
#define __LOG_IS_ENABLE(level, name)    ___LOG_IS_ENABLE(level, name)
#define _LOG_IS_ENABLE(level)           __LOG_IS_ENABLE(level, LOG_TAG_CONST)

#define _LOG_TAG            			LOG_TAG
#define LOG_IS_ENABLE(level)            _LOG_IS_ENABLE(level)

#define LVAL(str) 						#str
#define LNTOSTR(str) 					LVAL(str)

#define log_print						kss_printf

#define log_info(format, ...)			\
    if (LOG_IS_ENABLE(LOG_INFO))		\
        log_print("[Info]" _LOG_TAG format "\r\n", ## __VA_ARGS__)

#define log_debug(format, ...)			\
    if (LOG_IS_ENABLE(LOG_DEBUG))		\
        log_print("[Debug]" _LOG_TAG "[line:" LNTOSTR(__LINE__) "]" format "\r\n", ## __VA_ARGS__)

#define log_error(format, ...)			\
    if (LOG_IS_ENABLE(LOG_ERROR))		\
        log_print("[Error]" _LOG_TAG "[line:" LNTOSTR(__LINE__) "]" format "\r\n", ## __VA_ARGS__)

#endif /* RUNTIME_LOG_H_ */
