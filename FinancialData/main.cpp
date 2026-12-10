#include <fcntl.h>
#include <map>
#include <nlohmann/detail/exceptions.hpp>
#include <stdexcept>
#include <string>
#define CPPHTTPLIB_OPENSSL_SUPPORT
#include <httplib.h>
#include <nlohmann/json.hpp>
#include "../Solohttp.h"
#include "./LatestResult.hpp"

const char* BASE_URL = "https://api.frankfurter.dev";
const char* LATEST_ENPOINT = "/v2/rates?base=";
const char* HELP_KEY = "-h";
const char* BASE_KEY = "-q";
const char* QUOTE_KEY = "-e";
const char* BUDGET_KEY = "-b";

std::map<std::string, LatestResult> ParseResults(nlohmann::json response) {
    std::map<std::string, LatestResult> results;
    for(const auto& value : response) {
        LatestResult result;
        value["date"].get_to<std::string>(result.date);
        result.base = value.at("base").get<std::string>();
        value["quote"].get_to<std::string>(result.quote);
        value["rate"].get_to<double>(result.rate);
        results[result.quote] = result;
    }
    return results;
}

std::string GetArgument(int argc, char* argv[], const std::string& key) {
    for(int i = 1; i < argc; i++) {
        if (key == argv[i]) {
            if(key == HELP_KEY) {
                return argv[i];
            } else {
                if(i + 1 < argc) 
                    return argv[i + 1];
            }
        }
    }
    return "";
}

void PrintHelp() {
    std::cout << "./Financial" << BASE_KEY << " [query] " << 
        QUOTE_KEY << " [exchange] " << BUDGET_KEY << " [budget]\n" <<
        BASE_KEY << "\tbase currency to be exchanged for\n" <<
        QUOTE_KEY << "\tquote currency to be exchanged to\n" <<
        BUDGET_KEY << "\tamount that can be exchanged]\n"; 
}

double CalculateExchange(LatestResult& result, double& budget) {
    return budget / result.rate;
}

void PrintResults(LatestResult result, double budget) {
    std::cout << "Current " << result.base << " to " << result.quote
        << " exchange rate: " << result.rate << '\n';
    std::cout << "Your converted budget is: " << budget << '\n';
}

int main(int argc, char* argv[]) {
    nlohmann::json response;
    std::map<std::string, LatestResult> results;
    try {
        if(GetArgument(argc, argv, HELP_KEY) != "") {
            PrintHelp();
            return 0;
        }

        std::string query = GetArgument(argc, argv, BASE_KEY);
        if(query == "") 
            throw new std::runtime_error("base argument not supplied");

        std::string quote = GetArgument(argc, argv, QUOTE_KEY);
        if(quote == "")
            throw new std::runtime_error("quote argument not supplied");

        std::string budgetStr = GetArgument(argc, argv, BUDGET_KEY);
        if(budgetStr == "")
            throw new std::runtime_error("budget argument not supplied");
        double budget = std::stod(budgetStr);

        SoloHttp http(BASE_URL);

        response = http.Get(LATEST_ENPOINT + query, true);
        if(response == nullptr) return -1;

        results = ParseResults(response);
        double exchange =  CalculateExchange(results[quote], budget);
        PrintResults(results[quote], exchange);

        return 0;
    } 
    catch (nlohmann::detail::parse_error pe) {
        Output::PrintJSONParseError(pe);
    }
    catch(nlohmann::detail::invalid_iterator ii) {
        Output::PrintJSONInvalidIterator(ii);
    }
    catch(nlohmann::detail::type_error te) {
        Output::PrintJSONTypeError(te);
    }
    catch(nlohmann::detail::out_of_range oor) {
        Output::PrintJSONOutOfRange(oor);
    }
    catch(nlohmann::detail::other_error oe) {
        Output::PrintJSONOtherError(oe);
    }
    catch (std::exception ex) {
        std::cout << "Exception thrown: " << ex.what() << '\n';
        return -1;
    }
}