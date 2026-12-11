/* hosttest/wrap_recvfrom.c -- link-time recvfrom interposition
 * for the discovery-census gate. This sandbox forbids UDP sends
 * outright (EPERM, even loopback), so the drain's receive path
 * cannot be exercised over a real socket here. --wrap=recvfrom
 * feeds the sampler scripted datagrams instead: six beacons from
 * a fixed source, then EAGAIN forever. Everything downstream of
 * recvfrom in witness_jak.c -- classification, the discrx=
 * census, the first-tag receipts, source adoption -- runs for
 * real. (On an unrestricted host the plain test's live beacon
 * thread covers the same path over a real socket.) */
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <errno.h>

static int wrap_calls = 0;

ssize_t __wrap_recvfrom(int fd, void* buf, size_t len, int flags,
                        struct sockaddr* src, socklen_t* slen)
{
  (void)fd; (void)flags;
  wrap_calls++;
  if (wrap_calls <= 6) {
    const char* msg = "W2BEACON v=3 port=39731";
    const size_t m = strlen(msg);
    if (m > len) return -1;
    memcpy(buf, msg, m);
    if (src && slen) {
      struct sockaddr_in* sin = (struct sockaddr_in*)src;
      memset(sin, 0, sizeof(*sin));
      sin->sin_family = AF_INET;
      sin->sin_port = htons(39731);
      sin->sin_addr.s_addr = inet_addr("127.0.0.1");
      *slen = sizeof(*sin);
    }
    return (ssize_t)m;
  }
  errno = EAGAIN;
  return -1;
}
