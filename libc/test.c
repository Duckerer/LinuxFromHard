#include "lfhlibc.h"

static const char msg[] = "LIBC_OK\n";

int main(void)
{
    char buf[32];
    lfh_memset(buf, 0, sizeof(buf));
    lfh_memcpy(buf, msg, lfh_strlen(msg));
    lfh_write(1, buf, lfh_strlen(msg));
    lfh_exit(0);
    return 0;
}
