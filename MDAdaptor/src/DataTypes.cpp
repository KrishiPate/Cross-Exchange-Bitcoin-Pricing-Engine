#include "DataTypes.hpp"

namespace zebpay {
	namespace data {
		void FatQuote::merge(const FatQuote& other)
        {
            {
                std::vector<Order> merged;
                merged.reserve(bids_.size() + other.bids_.size());
                size_t i = 0;
                size_t j = 0;
                while (i < bids_.size() && j < other.bids_.size())
                {
                    if (bids_[i].price_ >= other.bids_[j].price_)
                        merged.push_back(bids_[i++]);
                    else
                        merged.push_back(other.bids_[j++]);
                }
                while (i < bids_.size())
                    merged.push_back(bids_[i++]);
                while (j < other.bids_.size())
                    merged.push_back(other.bids_[j++]);
                bids_ = std::move(merged);
            }
            {
                std::vector<Order> merged;
                merged.reserve(asks_.size() + other.asks_.size());
                size_t i = 0;
                size_t j = 0;
                while (i < asks_.size() && j < other.asks_.size())
                {
                    if (asks_[i].price_ <= other.asks_[j].price_)
                        merged.push_back(asks_[i++]);
                    else
                        merged.push_back(other.asks_[j++]);
                }
                while (i < asks_.size())
                    merged.push_back(asks_[i++]);
                while (j < other.asks_.size())
                    merged.push_back(other.asks_[j++]);
                asks_ = std::move(merged);
            }
        }
	}
}