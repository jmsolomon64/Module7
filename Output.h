#pragma once
#include <iostream>
#include <nlohmann/detail/exceptions.hpp>
#include <string>
#include <httplib.h>
#include <nlohmann/json.hpp>

const char* WHITE = "\033[37m";
const char*   RED = "\033[31m";
const char* GREEN = "\033[32m";
const char*   START_REQUEST = "[Starting Request]   ";
const char* SUCCESS_REQUEST = "[Successful Request] ";
const char*  FAILED_REQUEST = "[Failed Request]     ";
const char*      JSON_ERROR = "[JSON Error]         ";

struct Output {
    static void PrintGet(const httplib::Client* cli, const std::string& endpoint) {
        std::cout << WHITE <<   START_REQUEST << " \t " 
            << cli->host() << endpoint << '\n';
    }
    static void PrintGetError(const httplib::Client* cli, const std::string& endpoint, int status) {
        std::cout << RED   <<  FAILED_REQUEST <<  status << ' ' << WHITE 
            << cli->host() << endpoint << '\n';
    }
    static void PrintGetSuccess(const httplib::Client* cli, const std::string& endpoint, int status) {
        std::cout << GREEN << SUCCESS_REQUEST << status << ' ' << WHITE 
        << cli->host() << endpoint << WHITE << '\n';
    }
    static void PrintJSONParseError(nlohmann::detail::parse_error& pe) {
        std::cout << RED   << JSON_ERROR << "Parse Error at: " << 
            pe.what() << WHITE << '\n';
    }
    static void PrintJSONInvalidIterator(nlohmann::detail::invalid_iterator& ii) {
        std::cout << RED   << JSON_ERROR << "Invalide Iterator: " << 
            ii.what() << WHITE << '\n';
    }
    static void PrintJSONTypeError(nlohmann::detail::type_error te) {
        std::cout << RED   << JSON_ERROR << "Type Error: " << 
            te.what() << WHITE << '\n';
    }
    static void PrintJSONOutOfRange(nlohmann::detail::out_of_range oor) {
        std::cout << RED   << JSON_ERROR << "Out of Range: " << 
            oor.what() << WHITE << '\n';
    }
    static void PrintJSONOtherError(nlohmann::detail::other_error oe) {
        std::cout << RED   << JSON_ERROR << "Other Error: " << 
            oe.what() << WHITE << '\n';
    }
};