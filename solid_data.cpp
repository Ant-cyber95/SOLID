#include "solid_data.h"


TextData::TextData(std::string data)
    : data_(std::move(data)) {}

std::string TextData::print() const {
    return data_;
}


HtmlData::HtmlData(std::string data)
    : data_(std::move(data)) {}

std::string HtmlData::print() const {
    return "<html>" + data_ + "<html/>";
}


JsonData::JsonData(std::string data)
    : data_(std::move(data)) {}

std::string JsonData::print() const {
    return "{ \"data\": \"" + data_ + "\"}";
}
void saveTo(std::ofstream& file, const Printable& printable) {
    file << printable.print();
}
