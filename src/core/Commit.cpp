#include "Commit.h"

Commit::Commit(std::string hash, std::string parent, std::string authorName, long long time, std::string commitMessage)
    : commitHash(hash), parentHash(parent), author(authorName), timestamp(time), message(commitMessage) {}

const std::string& Commit::getCommitHash() const {
    return commitHash;
}

const std::string& Commit::getParentHash() const {
    return parentHash;
}

const std::string& Commit::getAuthor() const {
    return author;
}

long long Commit::getTimestamp() const {
    return timestamp;
}

const std::string& Commit::getMessage() const {
    return message;
}

const AVLTree<std::string, TrackedFile>& Commit::getFiles() const {
    return files;
}

void Commit::setAuthor(std::string authorName) {
    author = authorName;
}

void Commit::setMessage(std::string commitMessage) {
    message = commitMessage;
}

void Commit::addFile(const TrackedFile& file) {
    files.insert(file.getPath(), file);
}

void Commit::removeFile(const std::string& path) {
    files.remove(path);
}

TrackedFile* Commit::findFile(const std::string& path) {
    if (!files.contains(path))
        return nullptr;

    return &files.search(path);
}

bool Commit::hasFile(const std::string& path) const {
    return files.contains(path);
}