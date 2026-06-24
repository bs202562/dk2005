#ifndef DK_PLATFORM_H
#define DK_PLATFORM_H

#if __WINDOWS__
	#pragma warning(disable:4996)
	#pragma warning(disable:4819)
	#pragma warning(disable:4049)
	#pragma warning(disable:4217)
	#pragma warning(disable:4290)
	#pragma warning(disable:4297)
	#pragma warning(disable:4267)

	#include <io.h>
	#include <time.h> 
	//#define FD_SETSIZE 1024
	#ifndef WIN32_LEAN_AND_MEAN 
	#include <winsock2.h>		// ±ØÐëÔÚwindows.hÖ®Ç°°üº¬£¬ ·ñÔòÍøÂçÄ£¿é±àÒë»á³ö´í
	#include <mswsock.h> 
	#define WIN32_LEAN_AND_MEAN
	#endif
	#include <windows.h> 
	#include <unordered_map>
	#include <functional>
	#include <memory>

	#define MSG_NOSIGNAL 0

	// __PRETTY_FUNCTION__
	#define __PRETTY_FUNCTION__ __FUNCTION__
	#define random rand
#else
	#include <errno.h>
	#include <float.h>
	#include <pthread.h>	
	#include <fcntl.h>
	#include <unistd.h>
	#include <signal.h>
	#include <netdb.h>
	#include <iconv.h>
	#include <langinfo.h>   /* CODESET */
	#include <stdint.h>
	#include <signal.h>
	#include <net/if.h>
	#include <netinet/in.h>
	#include <netinet/tcp.h> 
	#include <netinet/ip.h>
	#include <arpa/inet.h>
	#include <tr1/unordered_map>
	#include <tr1/functional>
	#include <tr1/memory>
	#include <linux/types.h>
	#include <sys/time.h>
	#include <sys/types.h>
	#include <sys/ioctl.h>
	#include <sys/socket.h>
	#include <sys/uio.h>
	#include <sys/resource.h> 
	#include <linux/errqueue.h>
#endif

// c++11 lib
#include <mutex>
#include <thread>

typedef std::thread::id ThreadID;

#endif // DK_PLATFORM_H