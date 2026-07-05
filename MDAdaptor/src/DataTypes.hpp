#pragma once
#include <string>
#include <vector>

namespace zebpay {
	namespace data {
		enum Exchange {
			gemini,
			coinbase,
			SUPREMUM
		};
		struct RawQuote{
			Exchange exchange_;
			std::string raw_quote_;
		};
		struct Order {
			double quantity_;
			double price_;
		};
		struct FatQuote {
			std::vector<Order> bids_;
			std::vector<Order> asks_;
			void merge(const FatQuote& other);
		};
	}
}
