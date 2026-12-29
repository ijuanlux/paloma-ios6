// ios6.c : lo que Rust pide y iOS 6 no trae
#include <errno.h>
#include <fcntl.h>
#include <mach/mach_time.h>
#include <stdint.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>
int clock_gettime(clockid_t c, struct timespec *t) { if (c == 0) { struct timeval v; if (gettimeofday(&v, 0)) return -1; t->tv_sec = v.tv_sec; t->tv_nsec = v.tv_usec * 1000; return 0; }
    static mach_timebase_info_data_t b; if (!b.denom) mach_timebase_info(&b); uint64_t a = mach_absolute_time(), n = a / b.denom * b.numer + a % b.denom * b.numer / b.denom; t->tv_sec = n / 1000000000ull; t->tv_nsec = n % 1000000000ull; return 0; }
// kCCSuccess 0, kCCRNGFailure -4307. Nunca devuelve exito sin haber llenado todo
int CCRandomGenerateBytes(void *p, size_t n) { int f = open("/dev/urandom", O_RDONLY | O_CLOEXEC); if (f < 0) return -4307; char *b = p; while (n) { ssize_t k = read(f, b, n); if (k < 0 && errno == EINTR) continue; if (k <= 0) { close(f); return -4307; } b += k; n -= k; } close(f); return 0; }
