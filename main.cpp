#include <iostream>
#include <vector>

struct Position {
    int d_row;
    int d_col;

    constexpr bool is_on_last_row(size_t board_size) const {
        return d_row == board_size - 1;
    }

    constexpr bool is_on_last_column(size_t board_size) const {
        return d_col == board_size - 1;
    }

    constexpr Position get_start_of_next_row() const {
        return Position{this->d_row +1, 0};
    }

    constexpr Position get_next_col() const {
        return Position{this->d_row, this->d_row + 1};
    }

    friend std::ostream& operator<<(std::ostream &os, Position const& pos){
        os << '(' << pos.d_row << ", " << pos.d_col << ')';
        return os;
    }
};




int main(){

    return 0;
}
