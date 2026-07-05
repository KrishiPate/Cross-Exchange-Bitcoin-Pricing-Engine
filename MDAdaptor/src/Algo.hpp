#pragma once
#include <iostream>
#include "DataManager.hpp"

namespace zebpay {
	namespace Algo {
		class Algo {
		private:
			auto push_fat_quotes() {
				return [this](data::FatQuote&& fat_quote) {algo_queue_.enqueue(std::move(fat_quote));};
			}
			void processor_func() {
				while (true) {
					std::array<data::FatQuote, 1> elems;
					const auto el_begin = elems.begin();
					const auto n = algo_queue_.try_dequeue_bulk(el_begin, elems.size());
					if (n == 0) continue;
					const auto& fat_quote = *el_begin;
					return_price(fat_quote);
				}
			}
			void return_price(const data::FatQuote& quote) {
				auto sweep = [&](const std::vector<data::Order>& book) -> double {
					double accumulated = 0.0;
					for (const auto& level : book)
					{
						accumulated += level.quantity_;
						if (accumulated >= data::target_BTC_qty)
							return level.price_;
					}

					throw std::runtime_error("Insufficient liquidity");
					};

				double buy_price = sweep(quote.asks_);
				double sell_price = sweep(quote.bids_);
				std::cout << "To buy 10 BTC:" << ' ' << buy_price << '\n';
				std::cout << "To sell 10 BTC:" << ' ' << sell_price << '\n';
				std::cout << '\n';
			}

			DataManager::DataManager data_manager_;
			moodycamel::ConcurrentQueue<data::FatQuote> algo_queue_;
		public:
			Algo() :data_manager_(push_fat_quotes()) {}
			void Start() {
				processor_func();
			}
		};
	}
}