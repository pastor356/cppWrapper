#include "Resolver.hpp"


Resolver::resolve(std::string const& hostname, 
		std::string const& service, SocketParams const& params) const {

	struct addrinfo *res, hints;
	int err;

	memset(&hints, 0, sizeof(struct addrinfo));

	if(params.sock_role == SockRole::SOCK_SERV) 
		hints.ai_flags = AI_PASSIVE;

	if(params.numeric_host) 
		hints.ai_flags |= AI_NUMERICHOST;


	hints.ai_family = params.af_family;
	hints.ai_socktype = params.sock_type;

	if((err = getaddrinfo(hostname.c_str(), 
					service.c_str(), &hints, &res)) != 0) {
		logError << std::string{"getaddrinfo() failed: "} + gai_strerror(err);
		return(nullptr);
	}

	return(addrInfo(res, addrinfoDeleter));
}


