#include <iostream>
#include "Algo.hpp"

int main()
{
    try
    {
        zebpay::Algo::Algo b;
        b.Start();
    }
    catch (const std::exception& ex)
    {
        std::cerr << "Error: " << ex.what() << std::endl;
        curl_global_cleanup();
        return 1;
    }

    return 0;
}
