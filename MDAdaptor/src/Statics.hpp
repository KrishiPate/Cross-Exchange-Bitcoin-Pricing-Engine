#pragma once

#include <string>
#include <unordered_map>
#include "DataTypes.hpp"

namespace zebpay {
	namespace data {
		inline const std::unordered_map <Exchange, std::string> exchange_to_url_map{ 
			{
				{Exchange::coinbase, "https://api.exchange.coinbase.com/products/BTC-USD/book?level=2"},
				{Exchange::gemini, "https://api.gemini.com/v1/book/BTCUSD?limit_bids=50&limit_asks=50"}
			}
		};
		inline constexpr std::uint16_t exchange_query_window = 2000;
		
		inline constexpr double target_BTC_qty = 10;
	}
}
