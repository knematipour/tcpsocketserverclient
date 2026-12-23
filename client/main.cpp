#include <boost/asio.hpp>
#include <iostream>
#include <string>

using boost::asio::ip::tcp;

constexpr unsigned short SERVER_PORT = 5001;

int main(int argc, char* argv[])
{
    try
    {
        const std::string host =
            argc > 1 ? argv[1] : "raspi.local";

        boost::asio::io_context io_context;

        tcp::resolver resolver(io_context);

        const auto endpoints = resolver.resolve(
            tcp::v4(),
            host,
            std::to_string(SERVER_PORT)
        );

        tcp::socket socket(io_context);

        boost::asio::connect(socket, endpoints);

        std::cout << "Connected to: "
                  << socket.remote_endpoint()
                  << std::endl;

        std::cout << "Enter message: ";

        std::string message;

        if (!std::getline(std::cin, message))
        {
            return 1;
        }

        message += '\n';

        boost::asio::write(
            socket,
            boost::asio::buffer(message)
        );

        boost::asio::streambuf receive_buffer;

        boost::asio::read_until(
            socket,
            receive_buffer,
            '\n'
        );

        std::istream input_stream(&receive_buffer);

        std::string response;

        std::getline(input_stream, response);

        std::cout << "Server response: "
                  << response << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Client error: "
                  << e.what() << std::endl;

        return 1;
    }

    return 0;
}