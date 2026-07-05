#pragma once

#include <string>
#include <curl/curl.h>

namespace zebpay {
    namespace HTTPClient {
        class HttpClientBase{
        public:
            HttpClientBase() = default;
            HttpClientBase(const std::string& url);
            virtual void get(std::string& out_response) = 0;
            virtual ~HttpClientBase();
        protected:
            CURL* curl_ = nullptr;
            static size_t writeCallback(void* contents, size_t size, size_t nmemb, void* userp);
        };
    
    }
}