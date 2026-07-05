#pragma once
#include <thread>
#include "Statics.hpp"
#include "RateLimitedHTTPClient.hpp"

namespace zebpay {
	namespace MDAdaptor {
		namespace {
			const std::string& get_url_for_exchange(const data::Exchange exchange) {
				auto it = data::exchange_to_url_map.find(exchange);
				if (it == data::exchange_to_url_map.end())
					throw std::invalid_argument("No API end point provided to fetch the order book for the given exchange");
				return it->second;
			}
		}
		class MDAdaptor {
		public:
			template<typename ProcessorCallback>
			MDAdaptor(const data::Exchange exchange, const ProcessorCallback& processor_callback) :exchange_(exchange), http_client_(get_url_for_exchange(exchange_)) {
				adaptor_thread_ = std::jthread([this, processor_callback](std::stop_token st) {processor_func(st, processor_callback);});
			}
		private:
			template<typename ProcessorCallback>
			void processor_func(std::stop_token st, const ProcessorCallback& processor_callback) {
				while (!st.stop_requested()) {
					std::string response;
					http_client_.get(response);
					if (response.empty())
						continue;
					data::RawQuote raw_quote{ exchange_, std::move(response) };
					processor_callback(std::move(raw_quote));
				}
			}
			data::Exchange exchange_;
			HTTPClient::RateLimitedHTTPClient http_client_;
			std::jthread adaptor_thread_;
		};
	}
}