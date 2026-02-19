#include <iostream>
#include <vector>
#include <list>
#include <numeric>
#include <forward_list>
#include <algorithm>

struct interval {
    std::vector<int>::iterator start;
};

struct vertex_info{
    std::list<interval>::iterator in_class{};
    std::vector<int>::iterator in_order{};
    bool visited{};
};

struct vertex {
    std::vector<int> neighbors{};
};

struct graph {
    int n, m;
    std::vector<vertex> vertices{};
};


std::ostream& operator<<(std::ostream& out,const std::vector<int>& v) {
    int n = v.size();
    for (int i = 0; i < n; i++) {
        out << v[i] << " \n"[i == n - 1];
    }
    return out;
}

std::ostream& operator<<(std::ostream& stream, const std::list<interval>& v) {
    for (auto it = v.begin(); next(it) != v.end(); it++) {
        stream << "[ ";
        for (auto i = it->start; i != next(it)->start; i++) {
            stream << *i << " ";
        }
        stream << "]";
    }
    stream << "\n";
    return stream;
}

std::vector<int> lexbfs_ordering(const graph& g, const int v = 0) {
    // representation of partial ordering (consistent with partition)
    std::vector<int> ordering(g.n);
    std::iota(ordering.begin(), ordering.end(), 0);

    // representation of partition as a sequence of intervals on ordering
    std::list<interval> interval_list = {{ordering.begin()}, {ordering.end()}};

    // for each vertex point to its interval, order and keep if visited
    std::vector<vertex_info> info;
    info.reserve(g.n);

    for (auto it = begin(ordering); it != end(ordering); ++it)
        info.emplace_back(interval_list.begin(), it, false);

    // we will ensure that only one interval is created per extraction
    std::vector<bool> candidates(g.n, false);

    auto emplace_before = [&](auto iv, auto order) {
        interval_list.emplace(iv, order);
    };

    // move first element to the previous interval
    auto interval_extract = [&](std::list<interval>::iterator cl) { // make it so it cuts the first element from the class
        if(cl->start + 1 == next(cl)->start) {
            interval_list.erase(cl); // get rid of the singleton interval
        } else {
            cl->start++;
        }
    };

    auto swap_order = [](auto& lhs_order, auto& rhs_order) {
        std::swap(lhs_order, rhs_order); // swaps iterators
        std::iter_swap(lhs_order, rhs_order); // swaps contents of iterators
    };

    if(v) swap_order(info[0].in_order, info[v].in_order);

    auto extract = [&](int pivot) {
        auto& [cl, ord, vis] = info[pivot];
        if(vis) return; // only care about right neighbors

        // place the pivot on the start of its interval
        swap_order(ord, info[*cl->start].in_order);

        // merge pivot with previous interval
        auto prev = std::prev(cl);
        interval_extract(cl);
        cl = prev;
    };

    auto mark_class = [&](int u) {
        if(info[u].visited) return;
        candidates[*info[u].in_class->start] = true;
    };

    auto create_unmark = [&](int u) {
        if(info[u].visited) return;
        if(candidates[*info[u].in_class->start]) {
            emplace_before(info[u].in_class, info[u].in_class->start);
            candidates[*info[u].in_class->start] = false;
        }
    };

    auto partition_refinement = [&](const std::vector<int>& S) {
        for (auto u: S) {
            mark_class(u); // mark which intervals will be extracted from
        }
        for (auto u: S) {
            create_unmark(u); // create an interval prior to each marked interval
        }
        for (auto u: S) {
            extract(u); // move elements from S to created intervals
        }
    };

    auto select_first = [&](int i) {
        int pivot = ordering[i];
        info[pivot].visited = true;
        interval_extract(info[pivot].in_class);
        return pivot;
    };

    int i = 0;
    while(i < g.n) {
        std::cout << interval_list;
        int pivot = select_first(i);
        partition_refinement(g.vertices[pivot].neighbors);
        i++;
    }

    std::reverse(ordering.begin(), ordering.end());
    return ordering;
}



int main() {
    int n, m; std::cin >> n >> m;
    graph g {
        n, m, std::vector<vertex>(n)
    };
    for (int i = 0; i < m; i++) {
        int a, b;
        std::cin >> a >> b;
        g.vertices[a].neighbors.emplace_back(b);
        g.vertices[b].neighbors.emplace_back(a);
    }
    std::cout << lexbfs_ordering(g, 3);
}