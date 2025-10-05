#ifndef UTILS_HEADER
#define UTILS_HEADER


#include <stdint.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <memory>
#include <limits>

#include <stdio.h>
#include "stdsoap2.h"
#include "wsseapi.h"
#include "smacros.h"
#include "wsddapi.h"
#include "soapH.h"

struct socket_param_t
{
    const char *host_or_IP;   // "google.com"  or "192.168.1.1"
    uint16_t    port;
    int         domain;       // PF_INET | PF_INET6 | PF_LOCAL  see man 3 socket
    int         type;         // SOCK_STREAM (TCP) | SOCK_DGRAM (UDP)
    int         protocol;     // IPPROTO_TCP | IPPROTO_UDP ...
    uint16_t    queue_len;    // len for listen()
    int         non_block;    // != 0 - set non_block mode
};


class FSUtil {
public:
    static off_t file_size(const char *file_name);
    static off_t ffile_size(int fd);

    static int set_blocking(int fd, int blocking);

    static int set_nonblock_mode(int fd);
    static int set_block_mode(int fd);

    static int count_files_in_dir(const char *dir_name);

    static int write_loop(int fd, char *buf, size_t buf_len, int timeout_in_usec, int count_loop);
    static int read_loop(int fd, char *buf, size_t buf_len, int timeout_in_usec, int count_loop);
};

class NetUtil {
public:
    static int host_or_ip_to_addr(const char *host_or_IP, int af, void *addr);
    static int get_ip_of_host(const char *host_name, int af, char *IP);

    static int get_addr_of_if(const char *if_name, int af, void *addr);
    static int get_ip_of_if(const char *if_name, int af, char *IP);


    static int wait_connect(int sd, unsigned int timeout_in_ms);


    static int connect_to_ipv4_socket(struct socket_param_t *socket_param);
    static int connect_to_ipv6_socket(struct socket_param_t *socket_param);
    static int connect_to_socket(struct socket_param_t *socket_param);


    static int create_passive_ipv4_socket(struct socket_param_t *socket_param);
    static int create_passive_ipv6_socket(struct socket_param_t *socket_param);
    static int create_passive_socket(struct socket_param_t *socket_param);


    static int send_loop(int sd, char *buf, size_t buf_len, int timeout_in_usec, int count_loop);
    static int recv_loop(int sd, char *buf, size_t buf_len, int timeout_in_usec, int count_loop);
};


// for WSDD
#define WSDD_MULTICAST_IP     "239.255.255.250"
#define WSDD_SERVER_PORT      3702

#define SOAP_WSDD_TS_ADDRESS  "soap.udp://239.255.255.250:3702"

struct wsdd_param_t
{
    const char* if_name;        // bind this interface for Multicast
    const char* endpoint;       // my address - where they can find me for WS-Discovery
    const char* type;           // type of ONVIF service
    const char* scope;          // scope(s) of ONVIF service
    const char* xaddr;          // address of ONVIF service

    uint32_t    metadata_ver;
};

const char* get_xaddr(struct wsdd_param_t *wsdd_param);
const char* get_rand_endpoint(struct soap *soap_srv);

void send_hello(struct soap *soap_srv, struct wsdd_param_t *wsdd_param);
void send_bye(struct soap *soap_srv, struct wsdd_param_t *wsdd_param);


// for stool

template<typename T>
T* soap_new_ptr(struct soap* soap, T value) {
    T* ptr = (T*)soap_malloc(soap, sizeof(T));
    if(ptr)
        *ptr = value;

    return ptr;
}

inline std::string* soap_new_std_string(struct soap* soap, const std::string& value) {
    auto str = soap_new_std__string(soap);
    if(str)
        *str = value;

    return str;
}

inline std::string* soap_new_std_string(struct soap* soap, const char* value) {
    auto str = soap_new_std__string(soap);
    if(str)
        *str = value;

    return str;
}


// for authentication
// for admin
#define AUTHREALM "IPC_CAM"
#define USERNAME "admin"
#define PASSWORD "admin"

// ACCESS CLASSES
enum class AccessClassesType {
    UNKNOW,
    PRE_AUTH,               // The service shall not require user authentication.
    READ_SYSTEM,
    READ_SYSTEM_SENSITIVE,
    READ_SYSTEM_SECRET,
    WRITE_SYSTEM,
    UNRECOVERABLE,
    READ_MEDIA,
    ACTUATE,
};

/* HTTP Digest Authentication */
// int http_digest_auth(struct soap *soap);
/* WS-Username Token */
int onvif_access_control(struct soap *soap, AccessClassesType access_classes);

inline int auth_checkout(struct soap *soap, AccessClassesType access_classes) {
    int ret = onvif_access_control(soap, access_classes);
    if (ret != SOAP_OK)
        soap->error = 401;
    
    return ret;
}

// only for ter:NotSupported
void MakeFaultENV(struct soap* soap);
#endif //NET_UTILS_HEADER
