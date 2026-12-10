#pragma once
#include <cstddef>
#define CPPHTTPLIB_OPENSSL_SUPPORT
#include <httplib.h>
#include <nlohmann/json.hpp>
#include "./Output.h"

class SoloHttp {
    public:
        SoloHttp(const std::string baseUrl) : cli(httplib::Client(baseUrl)) { }
        nlohmann::json Get(const std::string& endpoint, bool verbose = false) {
            if (verbose) Output::PrintGet(&this->cli, endpoint);
            if (auto res = this->cli.Get(endpoint)) {
                if(res->status < 200 && res->status >= 300) {
                    Output::PrintGetError(&this->cli, endpoint, res->status);
                    return nullptr;
                } 
                if(verbose) Output::PrintGetSuccess(&this->cli, endpoint, res->status);
                return nlohmann::json::parse(res->body);
            }
            return nullptr;
        } 
    private:
        httplib::Client cli;
};