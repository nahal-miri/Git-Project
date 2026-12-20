#include "Config.h"

Config::Config() : authorName(""), authorEmail("") {}

void Config::setAuthorName(const std::string& name) {
    authorName = name;
}

void Config::setAuthorEmail(const std::string& email) {
    authorEmail = email;
}

const std::string& Config::getAuthorName() const {
    return authorName;
}

const std::string& Config::getAuthorEmail() const {
    return authorEmail;
}