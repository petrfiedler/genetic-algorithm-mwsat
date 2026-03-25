#include "cli_parser.h"

using namespace std;

CLIParser::CLIParser(int argc, char *argv[], const string &error_msg)
{
    for (int i = 1; i < argc; i += 2)
    {
        if (i + 1 >= argc)
        {
            throw invalid_argument(error_msg);
        }
        args[argv[i]] = argv[i + 1];
    }
}

string CLIParser::get_string(const string &key) const
{
    if (args.find(key) == args.end())
    {
        throw invalid_argument("Missing argument: " + key);
    }
    return args.at(key);
}

double CLIParser::get_double(const string &key) const
{
    return stod(get_string(key));
}

size_t CLIParser::get_size_t(const string &key) const
{
    return stoul(get_string(key));
}
