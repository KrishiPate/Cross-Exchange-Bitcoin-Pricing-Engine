#pragma once
#include <iostream>
#include <vector>
#include "MDAdaptor.hpp"

namespace zebpay {
	namespace MDAdaptor {
		class MDAdaptorManager {
		public:
			template<typename ProcessorCallback>
			explicit MDAdaptorManager(const ProcessorCallback& processor_callback) {
				curl_global_init(CURL_GLOBAL_DEFAULT);
				md_adaptors_.reserve(data::Exchange::SUPREMUM);
				for (std::int8_t i = 0; i < data::Exchange::SUPREMUM; i++) {
					const auto exchange = static_cast<data::Exchange>(i);
					md_adaptors_.emplace_back(exchange, processor_callback);
				}
			}
			~MDAdaptorManager() {
				curl_global_cleanup();
			}
		private:
			std::vector<MDAdaptor> md_adaptors_;
		};
	}
}