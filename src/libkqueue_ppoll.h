#ifndef DARLING_LIBKQUEUE_PPOLL_H
#define DARLING_LIBKQUEUE_PPOLL_H

// ppoll(2), exported by libsystem_kernel for libkqueue: platform.c's hires kevent wait polls the
// kqueue's epoll descriptor, which is in Darling's internal descriptor range (10240 and up) and
// cannot be put in a Darwin fd_set (1024 descriptors). libkqueue is built with HAVE_DECL_PPOLL=1
// and this declaration force-included (see src/CMakeLists.txt).
#include <poll.h>
#include <signal.h>
#include <time.h>

int ppoll(struct pollfd* fds, unsigned int nfds, const struct timespec* timeout, const sigset_t* sigmask);

#endif // DARLING_LIBKQUEUE_PPOLL_H
