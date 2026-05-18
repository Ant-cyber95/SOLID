#include <iostream>
#include <fstream>
#include <cassert>
#include <string>
#include "solid_data.h"

std::string readFile(const std::string& filepath) {
    std::ifstream file(filepath);
    std::string content;
    std::string line;
    while (std::getline(file, line)) {
        if (!content.empty()) {
            content += "\n";
        }
        content += line;
    }
    return content;
}

int main() {
    // ==========================================
    // Тест 1: TextData
    // ==========================================
    std::cout << "=== Тест 1: TextData ===" << std::endl;
    {
        TextData text("Hello world");
        std::string result = text.print();
        std::cout << result << std::endl;
        assert(result == "Hello world");

        std::ofstream file("text_output.txt", std::ios::trunc);
        saveTo(file, text);
        file.close();

        assert(readFile("text_output.txt") == "Hello world");
        std::cout << "Тест 1 пройден!" << std::endl;
    }

    std::cout << std::endl;

    // ==========================================
    // Тест 2: HtmlData
    // ==========================================
    std::cout << "=== Тест 2: HtmlData ===" << std::endl;
    {
        HtmlData html("Hello world");
        std::string result = html.print();
        std::cout << result << std::endl;
        assert(result == "<html>Hello world<html/>");

        std::ofstream file("html_output.txt", std::ios::trunc);
        saveTo(file, html);
        file.close();

        assert(readFile("html_output.txt") == "<html>Hello world<html/>");
        std::cout << "Тест 2 пройден!" << std::endl;
    }

    std::cout << std::endl;

    // ==========================================
    // Тест 3: JsonData
    // ==========================================
    std::cout << "=== Тест 3: JsonData ===" << std::endl;
    {
        JsonData json("Hello world");
        std::string result = json.print();
        std::cout << result << std::endl;
        assert(result == "{ \"data\": \"Hello world\"}");

        std::ofstream file("json_output.txt", std::ios::trunc);
        saveTo(file, json);
        file.close();

        assert(readFile("json_output.txt") == "{ \"data\": \"Hello world\"}");
        std::cout << "Тест 3 пройден!" << std::endl;
    }

    std::cout << std::endl;

    // ==========================================
    // Тест 4: Полиморфизм
    // ==========================================

    std::cout << "=== Тест 4: Полиморфизм ===" << std::endl;
    {
        TextData text("text");
        HtmlData html("html");
        JsonData json("json");

        
        const Printable* items[] = { &text, &html, &json };

        std::ofstream file("all_output.txt", std::ios::trunc);
        for (const auto* item : items) {
            saveTo(file, *item);
            file << "\n";
        }
        file.close();

        std::string content = readFile("all_output.txt");
        std::string expected =
            "text\n"
            "<html>html<html/>\n"
            "{ \"data\": \"json\"}";

        std::cout << content << std::endl;
        assert(content == expected);
        std::cout << "Тест 4 пройден!" << std::endl;
    }

    std::cout << std::endl;

    // ==========================================
    // Тест 5: LSP 
    // ==========================================

    std::cout << "=== Тест 5: LSP ===" << std::endl;
    {
        
        TextData text("a");
        HtmlData html("b");
        JsonData json("c");

       
        assert(text.print() == "a");
        assert(html.print() == "<html>b<html/>");
        assert(json.print() == "{ \"data\": \"c\"}");

        std::cout << "Тест 5 пройден!" << std::endl;
    }

    std::cout << std::endl;
    std::cout << "=========================" << std::endl;
    std::cout << "Все тесты пройдены!" << std::endl;
    std::cout << "=========================" << std::endl;

    return 0;
}
