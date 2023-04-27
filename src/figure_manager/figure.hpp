#ifndef FIGURE_H
#define FIGURE_H

#include <iostream>
#include <string>
#include <iostream>
#include <fstream>
#include <string>
#include "../../rapidjson/document.h"
#include <vector>
#include <sstream>

#define SIZE_STR "size"
#define AMOUNT_STR "amount"
#define PIECES_STR "pieces"
#define PIECE_STR "piece"
#define NAME_STR "name"

struct pieces_t {
    std::string piece;
    size_t amount;
};
struct figure_t {
    std::string name;
    pieces_t** pieces;
    size_t size;
};

class Figure {
    public:
        std::string figure_str;
        Figure(std::string& file_name);
        ~Figure();
        void print_figure();
        char* get_figure_name();
        size_t get_figure_size();
        static std::vector<std::string> getFiguresList(std::string figure_buffer);
        
    protected:
        figure_t figure;

    private:
        std::string get_json_string(const rapidjson::Value& object);
        uint get_json_uint(const rapidjson::Value& object);
        pieces_t** get_json_array(const rapidjson::Value& object);
};

#endif
