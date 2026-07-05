#include <stdexcept>
#include "HTTPClientBase.hpp"

namespace zebpay {
    namespace HTTPClient {
        HttpClientBase::HttpClientBase(const std::string& url)
        {
            curl_ = curl_easy_init();
            if (!curl_)
                throw std::runtime_error("Failed to initialize CURL");

            curl_easy_setopt(curl_, CURLOPT_URL, url.c_str());
            curl_easy_setopt(curl_, CURLOPT_WRITEFUNCTION, writeCallback);

            curl_easy_setopt(curl_, CURLOPT_FOLLOWLOCATION, 1L);
            curl_easy_setopt(curl_, CURLOPT_TIMEOUT, 10L);
            curl_easy_setopt(curl_, CURLOPT_SSL_VERIFYPEER, 1L);
            curl_easy_setopt(curl_, CURLOPT_SSL_VERIFYHOST, 2L);

            curl_easy_setopt(curl_, CURLOPT_USERAGENT, "ZebPayMDAdaptor/1.0");
        }

        size_t HttpClientBase::writeCallback(void* contents, size_t size, size_t nmemb, void* userp)
        {
            size_t totalSize = size * nmemb;
            std::string* response = static_cast<std::string*>(userp);
            response->append(static_cast<char*>(contents), totalSize);

            return totalSize;
        }
        HttpClientBase::~HttpClientBase() {
            curl_easy_cleanup(curl_);
        }
    }
}