#include <stdexcept>
#include <sstream>
#include "Statics.hpp"
#include "RateLimitedHTTPClient.hpp"
namespace zebpay {
	namespace HTTPClient {
        namespace {
            bool can_query(const std::chrono::steady_clock::time_point last_req_ts) {
                const auto now = std::chrono::steady_clock::now();
                return ( std::chrono::duration_cast<std::chrono::milliseconds>(now - last_req_ts) >= std::chrono::milliseconds(data::exchange_query_window) );
            }
        }
        RateLimitedHTTPClient::RateLimitedHTTPClient(const std::string &url): HttpClientBase(url)
		{}
        void RateLimitedHTTPClient::get(std::string& out_response) {
            
            if (last_req_ts_ && !can_query(last_req_ts_.value()))
                return;

            curl_easy_setopt(curl_, CURLOPT_WRITEDATA, &out_response);
            
            last_req_ts_ = std::chrono::steady_clock::now();
            CURLcode res = curl_easy_perform(curl_);
            
            if (res != CURLE_OK)
            {
                std::string error = curl_easy_strerror(res);
                curl_easy_cleanup(curl_);
                throw std::runtime_error("CURL error: " + error);
            }

            long httpCode = 0;
            curl_easy_getinfo(curl_, CURLINFO_RESPONSE_CODE, &httpCode);
            if (httpCode != 200)
            {
                std::ostringstream oss;
                oss << "HTTP request failed.\n"
                    << "Status Code: " << httpCode << "\n"
                    << "Response Body: " << out_response;

                throw std::runtime_error(oss.str());
            }
		}
	}
}