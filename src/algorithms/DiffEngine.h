#ifndef DIFF_ENGINE_H
#define DIFF_ENGINE_H

#include <string>

class DiffEngine {
public:
    static std::string generateDiff(const std::string& oldContent, const std::string& newContent);

    static std::string createConflictContent(const std::string& ours, const std::string& theirs,
        const std::string& oursLabel, const std::string& theirsLabel);
};

#endif