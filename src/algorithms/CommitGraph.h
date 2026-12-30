#ifndef COMMIT_GRAPH_H
#define COMMIT_GRAPH_H

#include <string>
#include "../core/Commit.h"
#include "../datastructures/BST.h"
#include "../datastructures/MyHashMap.h"

class CommitGraph {
public:
    static bool isAncestor(BST<std::string, Commit>& commits, const std::string& ancestor, std::string tip) {
        while (!tip.empty() && commits.contains(tip)) {
            if (tip == ancestor)
                return true;

            tip = commits.search(tip).getParentHash();
        }

        return false;
    }

    static std::string lowestCommonAncestor(BST<std::string, Commit>& commits,
        std::string destination, std::string source) {
        MyHashMap<std::string, bool> visited;

        while (!destination.empty()) {
            visited.put(destination, true);
            destination = commits.search(destination).getParentHash();
        }

        while (!source.empty() && !visited.contains(source))
            source = commits.search(source).getParentHash();

        return source;
    }
};

#endif