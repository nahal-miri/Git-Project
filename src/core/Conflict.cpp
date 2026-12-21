#include "Conflict.h"

Conflict::Conflict() : filePath(""), baseContent(""), oursContent(""), theirsContent("") {}

void Conflict::setFilePath(const std::string& path) {
    filePath = path;
}

void Conflict::setBaseContent(const std::string& content) {
    baseContent = content;
}

void Conflict::setOursContent(const std::string& content) {
    oursContent = content;
}

void Conflict::setTheirsContent(const std::string& content) {
    theirsContent = content;
}

const std::string& Conflict::getFilePath() const {
    return filePath;
}

const std::string& Conflict::getBaseContent() const {
    return baseContent;
}

const std::string& Conflict::getOursContent() const {
    return oursContent;
}

const std::string& Conflict::getTheirsContent() const {
    return theirsContent;
}