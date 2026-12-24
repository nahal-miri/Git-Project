#include "Config.h"

Config::Config() : authorName(""), authorEmail("") {}

void Config::setAuthorName(const std::string& name) {
    authorName = name;
}

void Config::setAuthorEmail(const std::string& email) {
    authorEmail = email;
}

void Config::setRemotePath(const std::string& path) {
    remotePath = path;
}

const std::string& Config::getRemotePath() const {
    return remotePath;
}

const std::string& Config::getAuthorName() const {
    return authorName;
}

const std::string& Config::getAuthorEmail() const {
    return authorEmail;
}