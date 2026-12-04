#include <algorithm>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <iterator>
#include <list>
#include <stdexcept>
#include <string>
#include <vector>

template <typename Container>
void write_orders(const Container& orders, const std::string& filename) {
    std::ofstream file(filename);
    if (!file) {
        throw std::runtime_error("Cannot open " + filename + " for writing");
    }

    const char* separator = "";
    for (int order_id : orders) {
        file << separator << order_id;
        separator = " ";
    }
    file << '\n';
    file.close();
    if (!file) {
        throw std::runtime_error("Cannot write to " + filename);
    }
}

void write_list(const std::list<int>& orders, std::string filename) {
    write_orders(orders, filename);
}

int main() {
    std::ifstream file("orders.txt");
    if (!file) {
        std::cerr << "Cannot open orders.txt\n";
        return 1;
    }

    std::list<int> orders_list;
    for (int order_id; file >> order_id;) {
        orders_list.push_back(order_id);
    }
    file.close();

    const auto index = std::min<std::size_t>(2, orders_list.size());
    orders_list.insert(std::next(orders_list.begin(), index), 999);

    std::vector<int> orders_vector(orders_list.begin(), orders_list.end());
    const auto inserted = orders_vector.insert(orders_vector.begin() + 1, 777);
    std::cout << *inserted << '\n';

    try {
        write_list(orders_list, "list.txt");
        write_orders(orders_vector, "vector.txt");
    } catch (const std::runtime_error& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }

    return 0;
}
