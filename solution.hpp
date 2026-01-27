#pragma once

#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
#include <ranges>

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
        return Position{this->d_row, this->d_col + 1};
    }

    friend std::ostream& operator<<(std::ostream &os, Position const& pos){
        os << '(' << pos.d_row << ", " << pos.d_col << ')';
        return os;
    }
};


struct Queen {
    Position d_position;

    constexpr bool can_take(Position const& other_position) const{
        return d_position.d_row == other_position.d_row
            || d_position.d_col == other_position.d_col
            || std::abs(d_position.d_row - other_position.d_row) == std::abs(d_position.d_col - other_position.d_col);
    }

    friend std::ostream& operator<<(std::ostream &os, Queen const& queen){
        os << queen.d_position;
        return os;
    }
};

template <typename T>
concept Solution = std::ranges::random_access_range<T> && std::same_as<std::ranges::range_value_t<T>, Queen>;

template <size_t N>
using ArraySolution = std::array<Queen, N>;

using VectorSolution = std::vector<Queen>;

template <Solution S>
struct Partial_Solution {
    S d_solution;
    size_t d_number_of_pieces {};

    Partial_Solution(size_t board_size)
        requires std::is_same_v<S, VectorSolution> :
        d_solution {},
        d_number_of_pieces{0} {
        d_solution.resize(board_size);
    }

    Partial_Solution()
    requires (!std::is_same_v<S, VectorSolution>) = default;
    
    constexpr Partial_Solution create_updated(Position const &new_pos) const {
        Partial_Solution updated_partial_solution = *this;
        ++updated_partial_solution.d_number_of_pieces;
        updated_partial_solution.d_solution[d_number_of_pieces] = Queen{new_pos};
        return updated_partial_solution;
    }

    constexpr auto begin() const {
        return d_solution.begin();
    }

    constexpr auto end() const {
        return d_solution.begin() + d_number_of_pieces;
    }

};

template <Solution S>
constexpr void build_solution(std::vector<S> &solution_set,
                              size_t board_size,
                              Partial_Solution<S> current_partial_solution,
                              Position position_under_evaluation) {
    if (std::ranges::none_of(current_partial_solution, [&](Queen const &existing_queen) {
        return existing_queen.can_take(position_under_evaluation);
    })) {
        auto next_partial_solution = current_partial_solution.create_updated(position_under_evaluation);
        if (position_under_evaluation.is_on_last_row(board_size)) {
            solution_set.push_back(next_partial_solution.d_solution);
        } else {
            build_solution(solution_set, board_size, next_partial_solution, position_under_evaluation.get_start_of_next_row());
        }
    }
    
    if (!position_under_evaluation.is_on_last_column(board_size)){
        build_solution(solution_set, board_size, current_partial_solution, position_under_evaluation.get_next_col());
    }
}

template<size_t N, typename S = ArraySolution<N>>
constexpr std::vector<S> find_n_queens_solutions() {
    std::vector<S> solution_set{};
    build_solution<S>(solution_set, N, Partial_Solution<S>{}, Position{0,0});
    return solution_set;
}

constexpr std::vector<VectorSolution> find_n_queens_solutions(size_t board_size) {
    std::vector<VectorSolution> solution_set{};
    build_solution<VectorSolution>(solution_set, board_size, Partial_Solution<VectorSolution>{board_size}, Position{0,0});
    return solution_set;
}
