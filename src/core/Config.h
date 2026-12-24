#ifndef CONFIG_H
#define CONFIG_H

#include <string>

class Config {
private:
    std::string authorName;
    std::string authorEmail;
    std::string remotePath;

public:
    Config();

    void setAuthorName(const std::string& name);
    void setAuthorEmail(const std::string& email);
    void setRemotePath(const std::string& path);

    const std::string& getRemotePath() const;
    const std::string& getAuthorName() const;
    const std::string& getAuthorEmail() const;
};

#endif