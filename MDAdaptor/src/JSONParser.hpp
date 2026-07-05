#pragma once
#include <nlohmann/json.hpp>
#include "DataTypes.hpp"

namespace zebpay {
	class JSONParser {
	public:
		static void parse(const data::RawQuote& raw_quote, data::FatQuote& out_fat_quote);
	private:
		static void parse_coinbase(const std::string& json_str, data::FatQuote& out_fat_quote);
		static void parse_gemini(const std::string& json_str, data::FatQuote& out_fat_quote);
	};
}