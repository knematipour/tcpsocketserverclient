#include <boost/asio.hpp>
#include <iostream>

using boost::asio::ip::tcp;

int main()
{
    try
    {
        boost::asio::io_context io_context;
        tcp::endpoint endpoint(tcp::v4(), 5001);
        tcp::acceptor acceptor(io_context, endpoint);
        std::cout << "Server listening on port 5001"
                  << std::endl;
        tcp::socket socket(io_context);
        acceptor.accept(socket);
        std::cout << "Client connected: "
                  << socket.remote_endpoint()
                  << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}
