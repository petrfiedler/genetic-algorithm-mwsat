#pragma once

#include <string>
#include <stdexcept>
#include <unordered_map>

using namespace std;

class CLIParser
{
public:
    CLIParser(int argc, char *argv[], const string &error_msg);

    string get_string(const string &key) const;
    double get_double(const string &key) const;
    size_t get_size_t(const string &key) const;

private:
    unordered_map<string, string> args;
};
