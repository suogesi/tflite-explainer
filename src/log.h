#ifndef LOG_H
#define LOG_H

#define log_inner(format, ...)                                                 \
  printf("\x1b[90m[INNER] " format "\x1b[0m\n" __VA_OPT__(, ) __VA_ARGS__)
#define log_info(format, ...)                                                  \
  printf("\x1b[93m[INFO] " format "\x1b[0m\n" __VA_OPT__(, ) __VA_ARGS__)

#endif /* LOG_H */
