#include <boost/assert.hpp>
#include "JSONParser.hpp"

namespace zebpay {
	void JSONParser::parse(const data::RawQuote& raw_quote, data::FatQuote& out_fat_quote)
	{
		switch (raw_quote.exchange_) {
			case(data::Exchange::coinbase):
				parse_coinbase(raw_quote.raw_quote_, out_fat_quote);
				break;
			case(data::Exchange::gemini):
				parse_gemini(raw_quote.raw_quote_, out_fat_quote);
				break;
		}
	}
	void JSONParser::parse_coinbase(const std::string& json_str, data::FatQuote& out_fat_quote)
	{
        BOOST_ASSERT(out_fat_quote.bids_.empty() && out_fat_quote.asks_.empty());

        using nlohmann::json;
        json j;
        
        try
        {
            j = json::parse(json_str);
        }
        catch (const json::parse_error& e)
        {
            throw std::runtime_error(
                std::string("Coinbase JSON parse error: ") + e.what());
        }

        if (j.contains("bids") && j["bids"].is_array())
        {
            for (const auto& level : j["bids"])
            {
                if (!level.is_array() || level.size() < 2)
                    continue;
                double price = std::stod(level[0].get<std::string>());
                double qty = std::stod(level[1].get<std::string>());
                out_fat_quote.bids_.push_back({ qty, price });
            }
        }
        if (j.contains("asks") && j["asks"].is_array())
        {
            for (const auto& level : j["asks"])
            {
                if (!level.is_array() || level.size() < 2)
                    continue;
                double price = std::stod(level[0].get<std::string>());
                double qty = std::stod(level[1].get<std::string>());
                out_fat_quote.asks_.push_back({ qty, price });
            }
        }
	}
	void JSONParser::parse_gemini(const std::string& json_str, data::FatQuote& out_fat_quote)
	{
        BOOST_ASSERT(out_fat_quote.bids_.empty() && out_fat_quote.asks_.empty());

        using nlohmann::json;
        json j;
        try
        {
            j = json::parse(json_str);
        }
        catch (const json::parse_error& e)
        {
            throw std::runtime_error(
                std::string("Gemini JSON parse error: ") + e.what());
        }
        
        if (j.contains("bids") && j["bids"].is_array())
        {
            for (const auto& level : j["bids"])
            {
                if (!level.is_object())
                    continue;
                if (!level.contains("price") || !level.contains("amount"))
                    continue;
                double price = std::stod(level["price"].get_ref<const std::string&>());
                double qty = std::stod(level["amount"].get_ref<const std::string&>());
                out_fat_quote.bids_.push_back({ qty, price });
            }
        }
        if (j.contains("asks") && j["asks"].is_array())
        {
            for (const auto& level : j["asks"])
            {
                if (!level.is_object())
                    continue;
                if (!level.contains("price") || !level.contains("amount"))
                    continue;
                double price = std::stod(level["price"].get_ref<const std::string&>());
                double qty = std::stod(level["amount"].get_ref<const std::string&>());
                out_fat_quote.asks_.push_back({ qty, price });
            }
        }

	}
}