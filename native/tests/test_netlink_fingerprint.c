/* Exercise the actual netlink address formatter with synthetic address events. */
#include <assert.h>
#include "../jni/service/netlink.c"

static char *render(const char *address, unsigned lifetime, uint8_t flags, bool stable)
{
    struct {
        struct nlmsghdr h;
        struct ifaddrmsg a;
        char attrs[128];
    } msg = {0};
    msg.h.nlmsg_len = NLMSG_LENGTH(sizeof msg.a);
    msg.h.nlmsg_type = RTM_NEWADDR;
    msg.a.ifa_family = AF_INET6;
    msg.a.ifa_prefixlen = 64;
    msg.a.ifa_index = 7;
    msg.a.ifa_flags = flags;
    struct in6_addr ip;
    struct ifa_cacheinfo cache = { .ifa_valid = lifetime, .ifa_prefered = lifetime };
    assert(inet_pton(AF_INET6, address, &ip) == 1);
    assert(addattr(&msg.h, sizeof msg, IFA_ADDRESS, &ip, sizeof ip) == 0);
    assert(addattr(&msg.h, sizeof msg, IFA_CACHEINFO, &cache, sizeof cache) == 0);
    struct sbuf s = { calloc(1, 256), 0, 256 };
    assert(s.p);
    struct show_ctx c = { msg.a.ifa_index, &s, 0, stable };
    show_addr_cb(&msg.h, &c);
    return s.p;
}

int main(void)
{
    char *first = render("2001:db8::1", 300, 0, true);
    char *later = render("2001:db8::1", 299, IFA_F_DEPRECATED, true);
    char *handover = render("2001:db8::2", 299, IFA_F_DEPRECATED, true);
    char *display = render("2001:db8::1", 299, IFA_F_DEPRECATED, false);
    assert(strcmp(first, later) == 0);
    assert(strcmp(first, handover) != 0);
    assert(!strstr(later, "valid_lft") && !strstr(later, "preferred_lft") && !strstr(later, "deprecated"));
    assert(strstr(display, "valid_lft 299sec") && strstr(display, "deprecated"));
    free(first); free(later); free(handover); free(display);
    puts("network fingerprint: stable lifetime/status, detects address changes");
}
