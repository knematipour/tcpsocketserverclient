#include <boost/asio.hpp>
#include <iostream>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>

using boost::asio::ip::tcp;

constexpr unsigned short SERVER_PORT = 5001;

std::string get_timestamp()
{
    const auto now = std::chrono::system_clock::now();

    const std::time_t time =
        std::chrono::system_clock::to_time_t(now);

    std::tm utc_time{};

    gmtime_r(&time, &utc_time);

    std::ostringstream stream;

    stream << std::put_time(
        &utc_time,
        "%Y-%m-%d %H:%M:%S"
    ) << " UTC";

    return stream.str();
}

int main()
{
    try
    {
        boost::asio::io_context io_context;

        tcp::endpoint endpoint(tcp::v4(), SERVER_PORT);

        tcp::acceptor acceptor(io_context, endpoint);

        std::cout << "Server listening on port "
                  << SERVER_PORT << std::endl;

        while (true)
        {
            tcp::socket socket(io_context);

            acceptor.accept(socket);

            std::cout << "Client connected: "
                      << socket.remote_endpoint()
                      << std::endl;

            try
            {
                boost::asio::streambuf receive_buffer;

                boost::asio::read_until(
                    socket,
                    receive_buffer,
                    '\n'
                );

                std::istream input_stream(&receive_buffer);

                std::string message;

                std::getline(input_stream, message);

                std::cout << "Received message: "
                          << message << std::endl;

                const std::string response =
                    "[" + get_timestamp() + "] "
                    + message + "\n";

                boost::asio::write(
                    socket,
                    boost::asio::buffer(response)
                );

                std::cout << "Response sent: "
                          << response;
            }
            catch (const std::exception& e)
            {
                std::cerr << "Client error: "
                          << e.what() << std::endl;
            }
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Server error: "
                  << e.what() << std::endl;

        return 1;
    }

    return 0;
}