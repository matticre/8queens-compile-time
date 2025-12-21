#include "solution.hpp"
#include "test.hpp"

template<size_t N, typename T>
constexpr std::array<T, N> vec_to_array(std::vector<T> const &vec){
    std::array<T,N> out;
    std::copy(vec.begin(), vec.end(), out.begin());
    return out;
}

template<size_t N>
constexpr auto find_n_queens_solutions_array() {
    return vec_to_array<find_n_queens_solutions<N>().size()>(find_n_queens_solutions<N>());
}

int main(){
    static constexpr auto eight_queens_solutions = find_n_queens_solutions_array<8>();
    std::cout << (eight_queens_solutions.size()) << std::endl;
    return 0;
}
