#pragma once

#include <string>
#include <fstream>


class Printable {
public:
    virtual ~Printable() = default;
    virtual std::string print() const = 0;
};



class TextData : public Printable {
public:
    explicit TextData(std::string data);
    std::string print() const override;

private:
    std::string data_;
};

class HtmlData : public Printable {
public:
    explicit HtmlData(std::string data);
    std::string print() const override;

private:
    std::string data_;
};

class JsonData : public Printable {
public:
    explicit JsonData(std::string data);
    std::string print() const override;

private:
    std::string data_;
};


void saveTo(std::ofstream& file, const Printable& printable);
