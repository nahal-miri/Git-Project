#include "RepositoryStorage.h"
#include "FileManager.h"
#include "../exceptions/VcsException.h"

#include <filesystem>

namespace fs = std::filesystem;

RepositoryStorage::RepositoryStorage(const std::string& path, Repository& repo) : repositoryPath(path), repository(repo) {}

void RepositoryStorage::initialize() {
    if (FileManager::exists(gitPath("")))
        throw VcsException("Repository already initialized");

    FileManager::createDirectory(gitPath("commits"));
    FileManager::createDirectory(gitPath("refs/heads"));
    FileManager::createDirectory(gitPath("staging/files"));

    repository.clear();
    repository.getBranches().setRoot("main");
    repository.setHead("main", false);

    saveRepository();
}

void RepositoryStorage::saveRepository() {
    saveCommits();
    saveBranches();
    saveHead();
    saveConfig();
    saveStagingArea();
    saveMergeState();
}

void RepositoryStorage::loadRepository() {
    if (!FileManager::isDirectory(gitPath("")))
        throw VcsException("Repository is not initialized");

    repository.clear();

    loadCommits();
    loadBranches();
    loadHead();
    loadConfig();
    loadStagingArea();
    loadMergeState();
}

void RepositoryStorage::saveStagedFile(const std::string& filePath, const std::string& content) {
    FileManager::writeFile(stagedFilePath(filePath), content);
}

std::string RepositoryStorage::readStagedFile(const std::string& filePath) const {
    return FileManager::readFile(stagedFilePath(filePath));
}

void RepositoryStorage::removeStagedFile(const std::string& filePath) {
    std::string path = stagedFilePath(filePath);

    if (FileManager::exists(path))
        FileManager::deleteFile(path);
}

void RepositoryStorage::clearStagedFiles() {
    std::string path = gitPath("staging/files");

    try {
        fs::remove_all(path);
    }
    catch (const fs::filesystem_error& e) {
        throw VcsException(e.what());
    }

    FileManager::createDirectory(path);
}

void RepositoryStorage::saveCommitFile(const std::string& commitId, const std::string& filePath,
    const std::string& content) {
    FileManager::writeFile(commitFilePath(commitId, filePath), content);
}

std::string RepositoryStorage::readCommitFile(const std::string& commitId, const std::string& filePath) const {
    return FileManager::readFile(commitFilePath(commitId, filePath));
}

void RepositoryStorage::savePullRequests(const MyArrayList<PullRequest>& requests) {
    std::string content;
    writeString(content, std::to_string(requests.size()));

    for (int i = 0; i < requests.size(); i++) {
        const PullRequest& request = requests.get(i);

        writeString(content, std::to_string(request.getId()));
        writeString(content, request.getSourceBranch());
        writeString(content, request.getTargetBranch());
        writeString(content, request.getTitle());
        writeString(content, std::to_string(request.getStatus()));
    }

    FileManager::writeFile(gitPath("pull-requests/list"), content);
}

MyArrayList<PullRequest> RepositoryStorage::loadPullRequests() const {
    MyArrayList<PullRequest> requests;
    std::string path = gitPath("pull-requests/list");

    if (!FileManager::exists(path))
        return requests;

    std::string content = FileManager::readFile(path);
    size_t position = 0;
    long long count = toNumber(readString(content, position));

    for (long long i = 0; i < count; i++) {
        PullRequest request;

        request.setId((int)toNumber(readString(content, position)));
        request.setSourceBranch(readString(content, position));
        request.setTargetBranch(readString(content, position));
        request.setTitle(readString(content, position));
        request.setStatus((PullRequestStatus)toNumber(readString(content, position)));

        requests.add(request);
    }

    return requests;
}

std::string RepositoryStorage::gitPath(const std::string& relative) const {
    std::string root = repositoryPath + "/.mygit";
    return relative.empty() ? root : root + "/" + relative;
}

std::string RepositoryStorage::stagedFilePath(const std::string& filePath) const {
    checkRelativePath(filePath);
    return gitPath("staging/files/" + filePath);
}

std::string RepositoryStorage::commitFilePath(const std::string& commitId, const std::string& filePath) const {
    checkRelativePath(filePath);
    return gitPath("commits/" + commitId + "/files/" + filePath);
}

void RepositoryStorage::checkRelativePath(const std::string& filePath) {
    fs::path path(filePath);

    if (filePath.empty() || path.is_absolute() || path.has_root_name())
        throw VcsException("Invalid file path: " + filePath);

    for (const fs::path& part : path) {
        if (part == "..")
            throw VcsException("Path is outside the repository: " + filePath);
    }
}

void RepositoryStorage::saveCommits() {
    MyArrayList<std::string> ids = repository.getCommits().keys();
    std::string index;

    for (int i = 0; i < ids.size(); i++) {
        saveOneCommit(repository.getCommits().search(ids.get(i)));
        writeString(index, ids.get(i));
    }

    FileManager::writeFile(gitPath("commits/index"), index);
}

void RepositoryStorage::saveOneCommit(const Commit& commit) {
    std::string path = gitPath("commits/" + commit.getCommitHash() + "/meta");

    if (FileManager::exists(path))
        return;

    std::string content;

    writeString(content, commit.getCommitHash());
    writeString(content, commit.getParentHash());
    writeString(content, commit.getAuthor());
    writeString(content, std::to_string(commit.getTimestamp()));
    writeString(content, commit.getMessage());

    const AVLTree<std::string, TrackedFile>& files = commit.getFiles();
    writeString(content, std::to_string(files.size()));

    MyArrayList<std::string> paths = files.keys();

    for (int i = 0; i < paths.size(); i++) {
        const TrackedFile& file = files.search(paths.get(i));

        writeString(content, file.getPath());
        writeString(content, file.getContentHash());
        writeString(content, file.getIsPhysical() ? "1" : "0");
        writeString(content, file.getSourceCommitId());
    }

    FileManager::writeFile(path, content);
}

void RepositoryStorage::loadCommits() {
    std::string indexPath = gitPath("commits/index");

    if (!FileManager::exists(indexPath))
        return;

    std::string index = FileManager::readFile(indexPath);
    size_t position = 0;

    while (position < index.size())
        loadOneCommit(readString(index, position));
}

void RepositoryStorage::loadOneCommit(const std::string& hash) {
    std::string content = FileManager::readFile(gitPath("commits/" + hash + "/meta"));
    size_t position = 0;

    std::string commitHash = readString(content, position);
    std::string parentHash = readString(content, position);
    std::string author = readString(content, position);
    long long timestamp = toNumber(readString(content, position));
    std::string message = readString(content, position);

    Commit commit(commitHash, parentHash, author, timestamp, message);
    long long fileCount = toNumber(readString(content, position));

    for (long long i = 0; i < fileCount; i++) {
        TrackedFile file;

        file.setPath(readString(content, position));
        file.setContentHash(readString(content, position));
        file.setIsPhysical(readString(content, position) == "1");
        file.setSourceCommitId(readString(content, position));

        commit.addFile(file);
    }

    repository.getCommits().insert(commitHash, commit);
}

void RepositoryStorage::saveBranches() {
    MyArrayList<std::string> names = repository.getBranches().names();
    std::string index;

    for (int i = 0; i < names.size(); i++) {
        const std::string& branchName = names.get(i);
        const std::string* parentName = repository.getBranches().getParentName(branchName);
        std::string commitHash;

        if (repository.getReferences().hasReference(branchName))
            commitHash = repository.getReferences().getReference(branchName);

        std::string content;
        writeString(content, commitHash);
        writeString(content, parentName == nullptr ? "" : *parentName);
        writeString(content, repository.getBranches().getForkPoint(branchName));

        FileManager::writeFile(gitPath("refs/heads/" + branchName), content);
        writeString(index, branchName);
    }

    FileManager::writeFile(gitPath("branches"), index);
}

void RepositoryStorage::loadBranches() {
    std::string indexPath = gitPath("branches");

    if (!FileManager::exists(indexPath))
        return;

    std::string index = FileManager::readFile(indexPath);
    size_t position = 0;

    while (position < index.size()) {
        std::string branchName = readString(index, position);
        std::string content = FileManager::readFile(gitPath("refs/heads/" + branchName));
        size_t dataPosition = 0;

        std::string commitHash = readString(content, dataPosition);
        std::string parentName = readString(content, dataPosition);
        std::string forkPoint = readString(content, dataPosition);

        if (parentName.empty())
            repository.getBranches().setRoot(branchName);
        else
            repository.getBranches().addChild(parentName, branchName);

        repository.getBranches().setForkPoint(branchName, forkPoint);

        if (!commitHash.empty()) {
            repository.getReferences().setReference(branchName, commitHash);
            loadBranchHistory(branchName, forkPoint);
        }
    }
}

void RepositoryStorage::loadBranchHistory(const std::string& branchName, const std::string& forkPoint) {
    std::string hash = repository.getReferences().getReference(branchName);

    while (!hash.empty() && hash != forkPoint) {
        repository.getBranches().addCommitFirst(branchName, hash);
        hash = repository.getCommits().search(hash).getParentHash();
    }
}

void RepositoryStorage::saveHead() {
    std::string content = repository.getHead();

    if (!repository.isDetached())
        content = "ref: " + content;

    FileManager::writeFile(gitPath("HEAD"), content);
}

void RepositoryStorage::loadHead() {
    std::string content = FileManager::readFile(gitPath("HEAD"));

    while (!content.empty() && (content.back() == '\n' || content.back() == '\r'))
        content.pop_back();

    if (content.rfind("ref: ", 0) == 0)
        repository.setHead(content.substr(5), false);
    else
        repository.setHead(content, true);
}

void RepositoryStorage::saveConfig() {
    const Config& config = repository.getConfig();
    std::string content;

    writeString(content, config.getAuthorName());
    writeString(content, config.getAuthorEmail());
    writeString(content, config.getRemotePath());

    FileManager::writeFile(gitPath("config"), content);
}

void RepositoryStorage::loadConfig() {
    std::string path = gitPath("config");

    if (!FileManager::exists(path))
        return;

    std::string content = FileManager::readFile(path);
    size_t position = 0;

    repository.getConfig().setAuthorName(readString(content, position));
    repository.getConfig().setAuthorEmail(readString(content, position));
    repository.getConfig().setRemotePath(readString(content, position));
}

void RepositoryStorage::saveStagingArea() {
    const AVLTree<std::string, StagingEntry>& entries = repository.getStagingArea().getEntries();
    MyArrayList<std::string> paths = entries.keys();
    std::string content;

    for (int i = 0; i < paths.size(); i++) {
        const StagingEntry& entry = entries.search(paths.get(i));

        writeString(content, entry.getPath());
        writeString(content, std::to_string(entry.getType()));
        writeString(content, entry.getContentHash());
    }

    FileManager::writeFile(gitPath("staging/index"), content);
}

void RepositoryStorage::loadStagingArea() {
    std::string path = gitPath("staging/index");

    if (!FileManager::exists(path))
        return;

    std::string content = FileManager::readFile(path);
    size_t position = 0;

    while (position < content.size()) {
        StagingEntry entry;

        entry.setPath(readString(content, position));
        entry.setType((StagingType)toNumber(readString(content, position)));
        entry.setContentHash(readString(content, position));

        repository.getStagingArea().addEntry(entry);
    }
}

void RepositoryStorage::saveMergeState() {
    std::string path = gitPath("MERGE_STATE");
    const MergeState& state = repository.getMergeState();

    if (!state.isInProgress()) {
        if (FileManager::exists(path))
            FileManager::deleteFile(path);

        return;
    }

    std::string content;

    writeString(content, state.getSourceBranch());
    writeString(content, state.getDestinationBranch());
    writeString(content, state.getSourceCommitHash());
    writeString(content, state.getDestinationCommitHash());
    writeString(content, state.getBaseCommitHash());

    const MyArrayList<Conflict>& conflicts = state.getConflicts();
    writeString(content, std::to_string(conflicts.size()));

    for (int i = 0; i < conflicts.size(); i++) {
        const Conflict& conflict = conflicts.get(i);

        writeString(content, conflict.getFilePath());
        writeString(content, conflict.getBaseContent());
        writeString(content, conflict.getOursContent());
        writeString(content, conflict.getTheirsContent());
    }

    FileManager::writeFile(path, content);
}

void RepositoryStorage::loadMergeState() {
    std::string path = gitPath("MERGE_STATE");

    if (!FileManager::exists(path))
        return;

    std::string content = FileManager::readFile(path);
    size_t position = 0;
    MergeState& state = repository.getMergeState();

    state.setSourceBranch(readString(content, position));
    state.setDestinationBranch(readString(content, position));
    state.setSourceCommitHash(readString(content, position));
    state.setDestinationCommitHash(readString(content, position));
    state.setBaseCommitHash(readString(content, position));

    long long count = toNumber(readString(content, position));

    for (long long i = 0; i < count; i++) {
        Conflict conflict;

        conflict.setFilePath(readString(content, position));
        conflict.setBaseContent(readString(content, position));
        conflict.setOursContent(readString(content, position));
        conflict.setTheirsContent(readString(content, position));

        state.addConflict(conflict);
    }
}

void RepositoryStorage::writeString(std::string& content, const std::string& value) {
    content += std::to_string(value.size()) + "\n";
    content += value;
    content += "\n";
}

std::string RepositoryStorage::readString(const std::string& content, size_t& position) {
    long long length = toNumber(readLine(content, position));

    if (length < 0 || (size_t)length > content.size() - position)
        throw VcsException("Invalid repository data");

    std::string result = content.substr(position, length);
    position += length;

    if (position < content.size() && content[position] == '\n')
        position++;

    return result;
}

std::string RepositoryStorage::readLine(const std::string& content, size_t& position) {
    size_t end = content.find('\n', position);

    if (position >= content.size() || end == std::string::npos)
        throw VcsException("Invalid repository data");

    std::string result = content.substr(position, end - position);
    position = end + 1;

    return result;
}

long long RepositoryStorage::toNumber(const std::string& text) {
    try {
        return std::stoll(text);
    }
    catch (const std::exception&) {
        throw VcsException("Invalid repository data");
    }
}