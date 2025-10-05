#include <stdlib.h>
#include <stdio.h>  
#include <unistd.h>  
#include <string.h>
#include <errno.h>
#include <fcntl.h>

#include <sys/epoll.h>
#include <ifaddrs.h>
#include <netdb.h>
#include <dirent.h>
#include <sys/stat.h>

#include "utils.h"




/*
 * des: Get size of a file in bytes.
 *
 * in:  file_name  - The full path to file
 *
 * ret:  0 - success
 *      -1 - failure (see errno) off_t is a signed type so this is possible.
 */
off_t FSUtil::file_size(const char *file_name) {
    struct stat st;

    if(stat(file_name, &st) == 0)
        return st.st_size;


    return -1; //error Can't get info for file (see errno)
}



/*
 * des: Get size of a file in bytes.
 *
 * in:  fd - The file descriptor
 *
 * ret:  0 - success
 *      -1 - failure (see errno) off_t is a signed type so this is possible.
 */
off_t FSUtil::ffile_size(int fd) {
    struct stat st;

    if(fstat(fd, &st) == 0)
        return st.st_size;


    return -1; //error Can't get info for file (see errno)
}



/*
 * des: Set a file descriptor to blocking or non-blocking mode.
 *
 * in:  fd        - The file descriptor
 *      blocking  - 0 set non-blocking mode for fd
 *                - 1 set blocking mode for fd
 *
 * ret:  0 - success
 *      -1 - failure (see errno)
 */
int FSUtil::set_blocking(int fd, int blocking) {
    // Save the current flags
    int flags = fcntl(fd, F_GETFL, 0);
    if(flags == -1)
        return -1;


    if(blocking)
        flags &= ~O_NONBLOCK;
    else
        flags |= O_NONBLOCK;


    return fcntl(fd, F_SETFL, flags);
}



int FSUtil::set_nonblock_mode(int fd) {
    return FSUtil::set_blocking(fd, 0);
}



int FSUtil::set_block_mode(int fd) {
    return FSUtil::set_blocking(fd, 1);
}



/*
 * des:  function returns the number of files in a directory
 *
 * in:   const char *dir_name - the full path to the directory
 *
 * ret:  >= 0 - valid value
 *         -1 - failure (see errno)
 */
int FSUtil::count_files_in_dir(const char *dir_name) {

    DIR *dir;
    struct dirent *entry;
    int count = 0;

    if( !dir_name ) {
        errno = EINVAL;
        return -1;
    }

    dir = opendir(dir_name);
    if(dir == NULL)
        return -1;

    while( (entry = readdir(dir)) )
        count++;

    closedir(dir);
    return count;
}



/*
 * des:  The write_loop() function shall attempt to write buf_len bytes from the buffer
 *       pointed to by buf to the file associated with the open file descriptor, fd.
 *
 * in:   fd              - file descriptor
 *       buf             - pointer to data buffer
 *       buf_len         - count bytes for writing
 *       timeout_in_usec - timeout between cycles writing
 *       count_loop      - number of attempts to writing
 *
 * ret:  >= 0 - the number of bytes actually written to the file associated with fd
 *         -1 - failure (see errno)
 */
int FSUtil::write_loop(int fd, char *buf, size_t buf_len, int timeout_in_usec, int count_loop) {
    int   n, len;

    if( !buf || !buf_len ) {
        errno = EINVAL;
        return -1;
    }

    len = buf_len;

    while( (len > 0) && (count_loop-- > 0) ) {

        n = write(fd, buf, len);

        if( (n == -1) && (errno != EAGAIN) )
            return -1;                       // error writing

        if( n > 0 ) {
            buf += n;
            len -= n;
        }

        if(len <= 0)
            break;

        usleep(timeout_in_usec);
    }


    return (buf_len - len);  //return length of data writing
}



/*
 * des:  The read_loop() function shall attempt to read buf_len bytes from
 *       the file associated with the open file descriptor fd,
 *       into the buffer pointed to by buf.
 *
 * in:   fd              - file descriptor
 *       buf             - pointer to data buffer
 *       buf_len         - count bytes for reading
 *       timeout_in_usec - timeout between cycles reading
 *       count_loop      - number of attempts to reading
 *
 * ret:  >= 0 - number of bytes actually read from the file associated with fd
 *         -1 - failure (see errno)
 */
int FSUtil::read_loop(int fd, char *buf, size_t buf_len, int timeout_in_usec, int count_loop) {
    int   n, len;

    if( !buf || !buf_len ) {
        errno = EINVAL;
        return -1;
    }

    len = buf_len;

    while( (len > 0) && (count_loop-- > 0) ) {
        n = read(fd, buf, len);

        if( (n == -1) && (errno != EAGAIN) )
            return -1;                       // error reading


        if( n > 0 ) {
            buf += n;
            len -= n;
        }

        if(len <= 0)
            break;

        usleep(timeout_in_usec);
    }


    return (buf_len - len);  //return length of data reading
}


/*
 * des:   host_or_ip_to_addr function returns IP-address in,
 *        given in network byte order for host (host_name).
 *        for converting this address to a string, use the inet_ntop().
 *
 *
 * in:   host_or_IP- the host name in a string format of such "yandex.ru"
 *                   or IPv4 (xxx.xxx.xxx.xxx) or IPv6 see (RFC 1884)
 *                   or see: man gethostbyname2
 *       af        - valid address types are AF_INET or AF_INET6
 *       addr      - a pointer to the structure of the address,
 *                   which will be copied to the host address.
 *                   This format is an IP address is necessary
 *                   in functions such as connect()
 *                   for AF_INET:  struct sockaddr_in  *addr
 *                   for AF_INET6: struct sockaddr_in6 *addr
 *
 * ret:  0 - success
 *      -1 - failure (see errno)
 */
int NetUtil::host_or_ip_to_addr(const char *host_or_IP, int af, void *addr) {
    struct hostent *host;

    if( !host_or_IP || !addr ) {
        errno = EINVAL;
        return -1;
    }

    host = gethostbyname2(host_or_IP, af);
    if( !host )
      return -1;                        //possible DNS is not configured

    if( host->h_addrtype != af )
      return -1;                        //addrtype(format) not correct

    if( !host->h_addr_list[0] )
      return -1;                        //host is found, but no associated IP.

    memcpy(addr, host->h_addr_list[0], host->h_length);

    return 0; //good job
}



/*
 * des:   get_ip_of_host function returns IP-address in
 *        string format for host (host_name).
 *
 *
 * in:   host_name - the host name in a string format of such "yandex.ru"
 *       af        - valid address types are AF_INET and AF_INET6
 *       IP        - a pointer to the string for IP address
 *
 * ret:  0 - success
 *      -1 - failure (see errno)
 */
int NetUtil::get_ip_of_host(const char *host_name, int af, char *IP) {
    struct hostent *host;
    int addrstr_len;

    if( !host_name || !IP ) {
        errno = EINVAL;
        return -1;
    }

    if( af == AF_INET6)
        addrstr_len = INET6_ADDRSTRLEN;
    else
        addrstr_len = INET_ADDRSTRLEN;

    host = gethostbyname2(host_name, af);
    if( !host )
      return -1;                        //possible DNS is not configured

    if( !host->h_addr_list[0] )
      return -1;                        //host is found, but no associated IP.

    if(inet_ntop(af, (void *)host->h_addr_list[0], IP, addrstr_len) == NULL)
      return -1;

    return 0; //good job
}



/*
 * des:   get_addr_of_if function returns address specified in
 *        the network byte order for the network interface if_name.
 *
 *
 * in:   if_name - network interface name in a string format of such "eth0"
 *       af      - valid address types are AF_INET and AF_INET6
 *       addr    - a pointer to the structure of the in_addr or in6_addr,
 *                 which the host address will be copied to.
 *
 * ret:  0 - success
 *      -1 - failure (see errno)
 */
int NetUtil::get_addr_of_if(const char *if_name, int af, void *addr) {

    struct ifaddrs *ifa_head;
    struct ifaddrs *ifa_cur;
    int result, addr_len;
    void *src;

    if( !if_name || !addr ) {
        errno = EINVAL;
        return -1;
    }

    if( getifaddrs(&ifa_head) != 0 )
      return -1;

    result = -1;
    for( ifa_cur = ifa_head;  ifa_cur;  ifa_cur = ifa_cur->ifa_next ) {

        if( !ifa_cur->ifa_name )
            continue;

        if( !ifa_cur->ifa_addr )
            continue;

        if( ifa_cur->ifa_addr->sa_family != af )
            continue;

        if( strcmp(if_name, (char *)ifa_cur->ifa_name) != 0 )
            continue;

        if( af == AF_INET6) {
            addr_len = sizeof(struct in6_addr);
            src      = &(((struct sockaddr_in6 *)ifa_cur->ifa_addr)->sin6_addr);
        } else {
            addr_len = sizeof(struct in_addr);
            src      = &(((struct sockaddr_in *)ifa_cur->ifa_addr)->sin_addr);
        }

        memcpy(addr, src, addr_len);
        result = 0;  //good job
        break;
    }

    freeifaddrs(ifa_head);
    return result;
}



/*
 * des:   get_ip_of_if function returns IP-address in
 *        string format for the network interface if_name.
 *
 *
 * in:   if_name - network interface name in a string format of such "eth0"
 *       af      - valid address types are AF_INET and AF_INET6
 *       IP      - a pointer to the string for IP address
 *
 * ret:  0 - success
 *      -1 - failure (see errno)
 */
int NetUtil::get_ip_of_if(const char *if_name, int af, char *IP) {

    struct ifaddrs *ifa_head;
    struct ifaddrs *ifa_cur;
    int result, addrstr_len;;
    void *src;

    if( !if_name || !IP ) {
        errno = EINVAL;
        return -1;
    }

    if( getifaddrs(&ifa_head) != 0 )
      return -1;

    result = -1;
    for( ifa_cur = ifa_head;  ifa_cur;  ifa_cur = ifa_cur->ifa_next ) {
        if( !ifa_cur->ifa_name )
            continue;

        if( !ifa_cur->ifa_addr )
            continue;

        if( ifa_cur->ifa_addr->sa_family != af )
            continue;

        if( strcmp(if_name, (char *)ifa_cur->ifa_name) != 0 )
            continue;

        if( af == AF_INET6) {
            addrstr_len = INET6_ADDRSTRLEN;
            src         = &(((struct sockaddr_in6 *)ifa_cur->ifa_addr)->sin6_addr);
        } else {
            addrstr_len = INET_ADDRSTRLEN;
            src         = &(((struct sockaddr_in *)ifa_cur->ifa_addr)->sin_addr);
        }

        if(inet_ntop(af, src, IP, addrstr_len) != NULL)
          result = 0;  //good job

        break;
    }
    freeifaddrs(ifa_head);
    return result;
}



/*
 * des:   wait_connect function waiting when the complete connect for sd
 *
 *
 * in:   sd             - socket descriptor, for which you spend waiting
 *       timeout_in_ms  - timeout in milliseconds
 *
 * ret:  0 - success
 *      -1 - failure (see errno)
 */
int NetUtil::wait_connect(int sd, unsigned int timeout_in_ms) {

    struct epoll_event connect_event;
    int epoll_fd, num_events, error;
    socklen_t err_len;

    if( errno != EINPROGRESS )
        return -1;

    epoll_fd = epoll_create(1);
    if( epoll_fd == -1 )
        return -1;

    connect_event.data.fd = sd;
    connect_event.events  = EPOLLOUT | EPOLLIN | EPOLLERR;

    if( epoll_ctl(epoll_fd, EPOLL_CTL_ADD, sd, &connect_event) == -1 ) {
        close(epoll_fd);
        return -1;
    }

    memset(&connect_event, 0, sizeof(struct epoll_event));
    num_events = epoll_wait(epoll_fd, &connect_event, 1, timeout_in_ms);

    if(num_events <= 0) {
        close(epoll_fd);
        return -1;
    }

    error   = -1;
    err_len = sizeof(error);

    if( (getsockopt(sd, SOL_SOCKET, SO_ERROR, &error, &err_len) != 0) || (error != 0) ) {
        close(epoll_fd);
        return -1;
    }

    close(epoll_fd);
    return 0;         //good job
}



/*
 * des:  connecting to socket for parameters socket_param
 *
 *
 * in:   socket_param  - socket parameters (only IPv4)
 *
 * ret:  != -1 - success (socket descriptor)
 *       == -1 - failure (see errno)
 */
int NetUtil::connect_to_ipv4_socket(struct socket_param_t *socket_param) {

    struct sockaddr_in  sin;   //for IPv4
    int sd, ret;

    memset(&sin, 0, sizeof(struct sockaddr_in));
    sin.sin_family = AF_INET;
    sin.sin_port   = htons(socket_param->port);

    ret = NetUtil::host_or_ip_to_addr(socket_param->host_or_IP, socket_param->domain, &sin.sin_addr);
    if( ret != 0 )
        return -1;     //Can't get addr from host or IP

    sd = socket(socket_param->domain, socket_param->type, socket_param->protocol);
    if( sd == -1 )
        return -1;

    if( socket_param->non_block && FSUtil::set_nonblock_mode(sd) ) {
        close(sd);
        return -1;  //can't set non_block mode
    }

    if( socket_param->type == SOCK_DGRAM )
        return sd; //good job

    ret = connect(sd, (struct sockaddr *)&sin, sizeof(struct sockaddr_in));
    if( ret &&  NetUtil::wait_connect(sd, 2000) ) {
        close(sd);
        return -1;  //can't connect to socket
    }

    return sd; //good job
}



/*
 * des:  connecting to socket for parameters socket_param
 *
 *
 * in:   socket_param  - socket parameters (only IPv6)
 *
 * ret:  != -1 - success (socket descriptor)
 *       == -1 - failure (see errno)
 */
int NetUtil::connect_to_ipv6_socket(struct socket_param_t *socket_param) {

    struct sockaddr_in6  sin;   //for IPv6
    int sd, ret;

    memset(&sin, 0, sizeof(struct sockaddr_in6));
    sin.sin6_family = AF_INET6;
    sin.sin6_port   = htons(socket_param->port);

    ret = NetUtil::host_or_ip_to_addr(socket_param->host_or_IP, socket_param->domain, &sin.sin6_addr);
    if( ret != 0 )
        return -1;     //Can't get addr from host or IP

    sd = socket(socket_param->domain, socket_param->type, socket_param->protocol);
    if( sd == -1 )
        return -1;

    if( socket_param->non_block && FSUtil::set_nonblock_mode(sd) ) {
        close(sd);
        return -1;  //can't set non_block mode
    }

    if( socket_param->type == SOCK_DGRAM )
        return sd; //good job

    ret = connect(sd, (struct sockaddr *)&sin, sizeof(struct sockaddr_in6));
    if( ret &&  NetUtil::wait_connect(sd, 2000) ) {
        close(sd);
        return -1;  //can't connect to socket
    }

    return sd; //good job
}



/*
 * des:  connecting to socket for parameters socket_param
 *
 *
 * in:   socket_param  - socket parameters (IPv4 || IPv6)
 *
 * ret:  != -1 - success (socket descriptor)
 *       == -1 - failure (see errno)
 */
int NetUtil::connect_to_socket(struct socket_param_t *socket_param) {
    if( !socket_param  || !socket_param->host_or_IP ) {
        errno = EINVAL;
        return -1;
    }

    if(socket_param->domain == AF_INET6)
        return NetUtil::connect_to_ipv6_socket(socket_param);
    else
        return NetUtil::connect_to_ipv4_socket(socket_param);
}



/*
 * des:  create passive (server) socket for parameters socket_param
 *
 *
 * in:   socket_param  - socket parameters (only IPv4)
 *
 * ret:  != -1 - success (socket descriptor)
 *       == -1 - failure (see errno)
 */
int NetUtil::create_passive_ipv4_socket(struct socket_param_t *socket_param) {
    struct sockaddr_in  sin;   //for IPv4
    int sd;
    int on = 1;

    memset(&sin, 0, sizeof(struct sockaddr_in));
    sin.sin_family      = AF_INET;
    sin.sin_port        = htons(socket_param->port);
    sin.sin_addr.s_addr = htonl(INADDR_ANY);

    sd = socket(socket_param->domain, socket_param->type, socket_param->protocol);
    if( sd == -1 )
        return -1;

    //small hack that win error «Address already in use»
    if( setsockopt(sd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on)) != 0 ) {
        close(sd);
        return -1;
    }

    if( bind(sd, (struct sockaddr *)&sin, sizeof(struct sockaddr_in)) != 0 ) {
        close(sd);
        return -1;
    }

    if( (socket_param->type == SOCK_STREAM) && listen(sd, socket_param->queue_len) ) {
        close(sd);
        return -1;
    }

    if( socket_param->non_block && FSUtil::set_nonblock_mode(sd) ) {
        close(sd);
        return -1;  //can't set non_block mode
    }

    return sd; //good job
}



/*
 * des:  create passive (server) socket for parameters socket_param
 *
 *
 * in:   socket_param  - socket parameters (only IPv6)
 *
 * ret:  != -1 - success (socket descriptor)
 *       == -1 - failure (see errno)
 */
int NetUtil::create_passive_ipv6_socket(struct socket_param_t *socket_param) {
    struct sockaddr_in6  sin;   //for IPv6
    int sd;
    int on = 1;

    memset(&sin, 0, sizeof(struct sockaddr_in6));
    sin.sin6_family      = AF_INET6;
    sin.sin6_flowinfo    = 0;
    sin.sin6_port        = htons(socket_param->port);
    sin.sin6_addr        = in6addr_any;

    sd = socket(socket_param->domain, socket_param->type, socket_param->protocol);
    if( sd == -1 )
        return -1;

    //small hack that win error «Address already in use»
    if( setsockopt(sd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on)) != 0 ) {
        close(sd);
        return -1;
    }

    if( bind(sd, (struct sockaddr *)&sin, sizeof(struct sockaddr_in6)) != 0 ) {
        close(sd);
        return -1;
    }

    if( (socket_param->type == SOCK_STREAM) && listen(sd, socket_param->queue_len) ) {
        close(sd);
        return -1;
    }

    if( socket_param->non_block && FSUtil::set_nonblock_mode(sd) ) {
        close(sd);
        return -1;  //can't set non_block mode
    }
    return sd; //good job
}



/*
 * des:  create passive (server) socket for parameters socket_param
 *
 *
 * in:   socket_param  - socket parameters (IPv4 | IPv6)
 *
 * ret:  != -1 - success (socket descriptor)
 *       == -1 - failure (see errno)
 */
int NetUtil::create_passive_socket(struct socket_param_t *socket_param) {
    if( !socket_param ) {
        errno = EINVAL;
        return -1;
    }

    if(socket_param->domain == AF_INET6)
        return NetUtil::create_passive_ipv6_socket(socket_param);
    else
        return NetUtil::create_passive_ipv4_socket(socket_param);

}



/*
 * des:  The send_loop() function shall attempt to write buf_len bytes from the buffer
 *       pointed to by buf to the socket associated with the open socket descriptor, sd.
 *
 * in:   sd              - socket descriptor
 *       buf             - pointer to data buffer
 *       buf_len         - count bytes for writing
 *       timeout_in_usec - timeout between cycles writing
 *       count_loop      - number of attempts to writing
 *
 * ret:  >= 0 - the number of bytes actually written to the socket associated with sd
 *         -1 - failure (see errno)
 */
int NetUtil::send_loop(int sd, char *buf, size_t buf_len, int timeout_in_usec, int count_loop) {
    int   n, len;

    if( !buf || !buf_len ) {
        errno = EINVAL;
        return -1;
    }
    len = buf_len;

    while( (len > 0) && (count_loop-- > 0) ) {
        n = send(sd, buf, len, 0);

        if( (n == -1) && (errno != EAGAIN) )
            return -1;                       // error sending

        if( n > 0 ) {
            buf += n;
            len -= n;
        }

        if(len <= 0)
            break;

        usleep(timeout_in_usec);
    }
    return (buf_len - len);  //return length of data sending
}



/*
 * des:  The recv_loop() function shall attempt to read buf_len bytes from
 *       the socket associated with the open socket descriptor sd,
 *       into the buffer pointed to by buf.
 *
 * in:   sd              - socket descriptor
 *       buf             - pointer to data buffer
 *       buf_len         - count bytes for reading
 *       timeout_in_usec - timeout between cycles reading
 *       count_loop      - number of attempts to reading
 *
 * ret:  >= 0 - number of bytes actually read from the socket associated with sd
 *         -1 - failure (see errno)
 */
int NetUtil::recv_loop(int sd, char *buf, size_t buf_len, int timeout_in_usec, int count_loop) {
    int   n, len;

    if( !buf || !buf_len ) {
        errno = EINVAL;
        return -1;
    }

    len = buf_len;

    while( (len > 0) && (count_loop-- > 0) ) {
        n = recv(sd, buf, len, 0);

        if( (n == -1) && (errno != EAGAIN) )
            return -1;                       // error reading

        if( n == 0 )
            return -1;                       // the connection is already closed by the client

        if( n > 0 ) {
            buf += n;
            len -= n;
        }

        if(len <= 0)
            break;

        usleep(timeout_in_usec);
    }
    return (buf_len - len);  //return length of data reading
}

/*
 * This function converts the template parameter (option) --xaddr
 * to final URL for the ONVIF service. If this option is specified on the command line
 * does not contain a template parameter %s function snprintf() just make a copy in a static array.
 * If option contains template parameter %s, it will be replaced by
 * IP addres of Network interface specified by --if_name option.
 *
 * Example:
 * ./wsdd --xaddr "http://192.168.1.1:2000/onvif/device_service" - will not be changed
 *
 * ./wsdd --xaddr "http://%s:2000/onvif/device_service" --if_name eth1
 * template %s will be replaced to the IP address of the network interface eth1
*/
const char* get_xaddr(struct wsdd_param_t *wsdd_param) {
    static char xaddr[128];
    char ip[INET_ADDRSTRLEN];

    if( NetUtil::get_ip_of_if(wsdd_param->if_name, AF_INET, ip) == 0 ) {
        snprintf(xaddr, sizeof(xaddr), wsdd_param->xaddr, ip);
    } else {
        snprintf(xaddr, sizeof(xaddr), wsdd_param->xaddr, "127.0.0.1");
    }

    return xaddr;
}



const char* get_rand_endpoint(struct soap *soap_srv) {
    static char tmp[48];      //UUID "urn:uuid:xxxxxxxx-xxxx-4xxx-yxxx-xxxxxxxxxxxx"
    const char *random_UUID = soap_wsa_rand_uuid(soap_srv);

    if(!random_UUID)
        return NULL;

    snprintf(tmp, sizeof(tmp), "%s", random_UUID);
    return tmp;
}

void send_hello(struct soap *soap_srv, struct wsdd_param_t *wsdd_param) {
    int res = soap_wsdd_Hello(soap_srv,
                              SOAP_WSDD_ADHOC,             // mode
                              SOAP_WSDD_TS_ADDRESS,        // address of TS
                              soap_wsa_rand_uuid(soap_srv),// message ID
                              NULL,
                              wsdd_param->endpoint,
                              wsdd_param->type,
                              wsdd_param->scope,
                              NULL,
                              get_xaddr(wsdd_param),
                              wsdd_param->metadata_ver);


    if(res == SOAP_OK)
        soap_print_fault(soap_srv, stderr);

    // if(res == SOAP_OK)
    //     soap_wsdd_listen(soap_srv, 1);
    // else
    //     soap_print_fault(soap_srv, stderr);
}



void send_bye(struct soap *soap_srv, struct wsdd_param_t *wsdd_param) {
    int res = soap_wsdd_Bye(soap_srv,
                            SOAP_WSDD_ADHOC,             // mode
                            SOAP_WSDD_TS_ADDRESS,        // address of TS
                            soap_wsa_rand_uuid(soap_srv),// message ID
                            wsdd_param->endpoint,
                            wsdd_param->type,
                            wsdd_param->scope,
                            NULL,
                            get_xaddr(wsdd_param),
                            wsdd_param->metadata_ver);

    if(res == SOAP_OK)
        soap_wsdd_listen(soap_srv, 1);
    else
        soap_print_fault(soap_srv, stderr);
}


int onvif_access_control(struct soap *soap, AccessClassesType access_classes) {
    // todo : More granular permission control
    if (access_classes == AccessClassesType::PRE_AUTH) {    // Unlimited access to resources
        soap_wsse_delete_Security(soap);
        return SOAP_OK;
    }

    const char *username = soap_wsse_get_Username(soap);
    if (username == NULL) {
        WARN_MSG("username is null\n");
        return 401;
    }

    if (strcmp(username, USERNAME)) {
        WARN_MSG("ERROR Username is error\n");
        return 401;
    }
    const char *password = "diecheng-bm";//PASSWORD;
    if (soap_wsse_verify_Password(soap, password)) {
        soap_wsse_delete_Security(soap);
        WARN_MSG("ERROR  Password is fault\r\n");
        return 401;
    }
    soap_wsse_delete_Security(soap);
    return SOAP_OK;
}

void MakeFaultENV(struct soap* soap) {
    soap->fault = (struct SOAP_ENV__Fault*)soap_malloc(soap, sizeof(struct SOAP_ENV__Fault));
    soap_default_SOAP_ENV__Fault(soap, soap->fault);  // 初始化默认值

    // 设置错误码
    soap->fault->SOAP_ENV__Code = (struct SOAP_ENV__Code*)soap_malloc(soap, sizeof(struct SOAP_ENV__Code));
    soap->fault->SOAP_ENV__Code->SOAP_ENV__Value = soap_strdup(soap, "SOAP-ENV:Sender");

    // 设置子错误码（可选）
    soap->fault->SOAP_ENV__Code->SOAP_ENV__Subcode = (struct SOAP_ENV__Code*)soap_malloc(soap, sizeof(struct SOAP_ENV__Code));
    soap->fault->SOAP_ENV__Code->SOAP_ENV__Subcode->SOAP_ENV__Value = soap_strdup(soap, "tt:NotSupported");

    // 设置错误原因
    soap->fault->SOAP_ENV__Reason = (struct SOAP_ENV__Reason*)soap_malloc(soap, sizeof(struct SOAP_ENV__Reason));
    soap->fault->SOAP_ENV__Reason->SOAP_ENV__Text = soap_strdup(soap, "The requested action is not supported");

    // 设置详细信息（可选）
    // soap->fault->SOAP_ENV__Detail = (struct SOAP_ENV__Detail*)soap_malloc(soap, sizeof(struct SOAP_ENV__Detail));
    // soap->fault->SOAP_ENV__Detail->__any = soap_strdup(soap, "<detail>Additional error details</detail>");
}

// int http_digest_auth(struct soap *soap)
// {
//     if (soap->authrealm && soap->userid)
//     {
//         node_t *user_node = search_node(g_onvif_cfg.users, compare_user, (char *)soap->userid);
//         if (user_node)
//         {
//             char *passwd = ((User *)(user_node->data))->password;
//             if (!strcmp(soap->authrealm, AUTHREALM))
//             {
//                 if (!http_da_verify_post(soap, passwd))
//                 {
//                     LOG_INFO("verify ok\r\n");
//                     return SOAP_OK;
//                 }
//             }
//         }
//     }
//     soap->authrealm = AUTHREALM;
//     return 401;
// }
