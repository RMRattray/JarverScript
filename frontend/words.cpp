#include "words.h"
#include <cctype>
#include <iostream>

std::string w_peek(std::ifstream &jsf) {
    // Save current position
    std::streampos currentPos = jsf.tellg();
    
    std::string word;
    char ch;
    
    // Skip leading whitespace
    while (jsf.get(ch) && std::isspace(ch) && ch != '\n') {
        // Continue skipping spaces and tabs, but not newlines
    }
    
    if (jsf.eof()) {
        jsf.clear();
        jsf.seekg(currentPos);
        return "";
    }
    
    // Handle newline as a word
    if (ch == '\n') {
        jsf.seekg(currentPos);
        return "\n";
    }
    
    // Handle punctuation as a word
    if (std::ispunct(ch)) {
        jsf.seekg(currentPos);
        return std::string(1, ch);
    }
    
    // Handle letters (word)
    if (std::isalpha(ch)) {
        word += ch;
        while (jsf.get(ch) && std::isalpha(ch)) {
            word += ch;
        }
        // Put back the last character that wasn't a letter
        if (!jsf.eof()) {
            jsf.unget();
        }
    }
    
    // Restore position
    jsf.clear();
    jsf.seekg(currentPos);
    
    return word;
}

std::string w_take(std::ifstream &jsf) {
    std::string word;
    char ch;
    
    // Skip leading whitespace
    while (jsf.get(ch) && std::isspace(ch) && ch != '\n') {
        // Continue skipping spaces and tabs, but not newlines
    }
    
    if (jsf.eof()) {
        jsf.clear();
        return "";
    }
    
    // Handle newline as a word
    if (ch == '\n') {
        return "\n";
    }
    
    // Handle punctuation as a word
    if (std::ispunct(ch)) {
        return std::string(1, ch);
    }
    
    // Handle letters (word)
    if (std::isalpha(ch)) {
        word += ch;
        while (jsf.get(ch) && std::isalpha(ch)) {
            word += ch;
        }
        // Put back the last character that wasn't a letter
        if (!jsf.eof()) {
            jsf.unget();
        }
    }
    
    return word;
}
