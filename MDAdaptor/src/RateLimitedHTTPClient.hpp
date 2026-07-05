#pragma once
#include <optional>
#include <chrono>
#include "DataTypes.hpp"
#include "HTTPClientBase.hpp"

namespace zebpay {
	namespace HTTPClient {
		class RateLimitedHTTPClient : public HttpClientBase {
		public:
			RateLimitedHTTPClient() = default;
			RateLimitedHTTPClient(const std::string& ur);
			void get(std::string &out_response) override;
			virtual ~RateLimitedHTTPClient() {};
		
		private:
			std::optional<std::chrono::steady_clock::time_point> last_req_ts_;
		};
	}
}