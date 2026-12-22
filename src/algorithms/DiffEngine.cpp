#include "DiffEngine.h"
#include "../datastructures/MyArrayList.h"

#include <sstream>

std::string DiffEngine::generateDiff(const std::string& oldContent, const std::string& newContent) {
    std::istringstream oldStream(oldContent);
    std::istringstream newStream(newContent);

    std::string line;

    MyArrayList<std::string> oldLines;
    MyArrayList<std::string> newLines;

    while (std::getline(oldStream, line))
        oldLines.add(line);

    while (std::getline(newStream, line))
        newLines.add(line);

    int oldSize = oldLines.size();
    int newSize = newLines.size();

    int** dp = new int*[oldSize + 1];

    for (int i = 0; i <= oldSize; i++)
        dp[i] = new int[newSize + 1];

    for (int i = 0; i <= oldSize; i++)
        dp[i][0] = 0;

    for (int j = 0; j <= newSize; j++)
        dp[0][j] = 0;

    for (int i = 1; i <= oldSize; i++) {
        for (int j = 1; j <= newSize; j++) {
            if (oldLines.get(i - 1) == newLines.get(j - 1))
                dp[i][j] = dp[i - 1][j - 1] + 1;

            else if (dp[i - 1][j] >= dp[i][j - 1])
                dp[i][j] = dp[i - 1][j];

            else
                dp[i][j] = dp[i][j - 1];
        }
    }

    int i = oldSize;
    int j = newSize;

    std::string result;

    while (i > 0 && j > 0) {
        if (oldLines.get(i - 1) == newLines.get(j - 1)) {
            result = " " + oldLines.get(i - 1) + "\n" + result;
            i--;
            j--;
        }
        else if (dp[i - 1][j] >= dp[i][j - 1]) {
            result = "-" + oldLines.get(i - 1) + "\n" + result;
            i--;
        }
        else {
            result = "+" + newLines.get(j - 1) + "\n" + result;
            j--;
        }
    }

    while (i > 0) {
        result = "-" + oldLines.get(i - 1) + "\n" + result;
        i--;
    }

    while (j > 0) {
        result = "+" + newLines.get(j - 1) + "\n" + result;
        j--;
    }

    for (int k = 0; k <= oldSize; k++)
        delete[] dp[k];

    delete[] dp;

    return result;
}

std::string DiffEngine::createConflictContent(const std::string& ours, const std::string& theirs,
    const std::string& oursLabel, const std::string& theirsLabel) {
    std::string result;

    result += "<<<<<<< " + oursLabel + "\n";
    result += ours;

    if (!ours.empty() && ours.back() != '\n')
        result += "\n";

    result += "=======\n";
    result += theirs;

    if (!theirs.empty() && theirs.back() != '\n')
        result += "\n";

    result += ">>>>>>> " + theirsLabel + "\n";

    return result;
}