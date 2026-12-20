#ifndef CONFIG_H
#define CONFIG_H

#include <string>

class Config {
private:
    std::string authorName;
    std::string authorEmail;

public:
    Config();

    void setAuthorName(const std::string& name);
    void setAuthorEmail(const std::string& email);

    const std::string& getAuthorName() const;
    const std::string& getAuthorEmail() const;
};

#endif