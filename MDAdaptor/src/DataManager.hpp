#pragma once
#include <array>
#include <moodycamel/concurrentqueue.h>
#include "JSONParser.hpp"
#include "MDAdaptorManager.hpp"

namespace zebpay {
	namespace DataManager {
		class DataManager {
		public:
			template<typename ProcessorCallback>
			explicit DataManager(const ProcessorCallback& processor_callback):adaptor_manager_(push_raw_quotes()) {
				data_manager_thread_ = std::jthread([this, &processor_callback](std::stop_token st) {processor_func(st, processor_callback);});
			}
		private:
			auto push_raw_quotes() {
				return [this](data::RawQuote&& raw_quote) {quote_handler_queue_.enqueue(std::move(raw_quote));};
			}
			template<typename ProcessorCallback>
			void processor_func(std::stop_token st, const ProcessorCallback& processor_callback) {
				while(!st.stop_requested()){
					std::array<data::RawQuote, 2> elems;
					const auto el_begin = elems.begin();
					const auto n = quote_handler_queue_.try_dequeue_bulk(el_begin, elems.size());
					if (n == 0) continue;
					const auto el_end = el_begin + n;
					data::FatQuote fat_quote;
					for (auto it = el_begin; it != el_end; it++) {
						data::FatQuote f;
						JSONParser::parse(*it, f);
						fat_quote.merge(f);
					}
					processor_callback(std::move(fat_quote));
				}
			}
			MDAdaptor::MDAdaptorManager adaptor_manager_;
			std::jthread data_manager_thread_;
			moodycamel::ConcurrentQueue<data::RawQuote> quote_handler_queue_;
		};
	}
}