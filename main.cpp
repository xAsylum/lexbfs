#include <iostream>
#include <vector>
#include <list>
#include <numeric>

struct interval {
    std::list<int>::iterator start{};
    bool marked = false;
};

struct vertex_info{
    std::list<interval>::iterator in_class{};
    std::list<int>::iterator in_order{};
    bool visited{};
};

struct vertex {
    std::vector<int> neighbors{};
};

struct graph {
    int n{}, m{};
    std::vector<vertex> vertices{};
};


std::ostream& operator<<(std::ostream& out,const std::vector<int>& v) {
    int n = v.size();
    for (int i = 0; i < n; i++) {
        out << v[i] << " \n"[i == n - 1];
    }
    return out;
}


std::vector<int> lexbfs_ordering(const graph& g, const std::vector<int>& initial_order) {
    // representation of partial ordering (consistent with partition)
    std::list<int> ordering;
    for (auto v : initial_order)
        ordering.emplace_back(v);


    // representation of partition as a sequence of intervals on ordering
    std::list<interval> interval_list;
    interval_list.emplace_back(ordering.begin());
    interval_list.emplace_back(ordering.end());

    std::vector<vertex_info> info(g.n);

    auto first_interval = interval_list.begin();
    auto it_ord = ordering.begin();

    for (int v : initial_order) {
        info[v].in_class = first_interval;
        info[v].in_order = it_ord++;
        info[v].visited = false;
    }

    auto extract = [&](int u) {
        auto& [cl, ord, vis] = info[u];
        if (vis) return;

        auto prev = std::prev(cl);          // safe because create_unmark inserted it for marked classes
        auto old_start = cl->start;         // remember boundary before any changes

        // Move u right before old_start (into prev class in the ordering)
        if (ord != old_start)
            ordering.splice(old_start, ordering, ord);

        // If prev was the freshly created empty interval, it must now start at u
        if (prev->start == old_start)
            prev->start = ord;

        // Remove u from its old class by advancing the old class start (or deleting singleton)
        if (std::next(old_start) == std::next(cl)->start) {
            interval_list.erase(cl);        // singleton class (u == old_start)
        } else {
            cl->start = std::next(ord);     // if u was start, advances; otherwise stays old_start
        }

        cl = prev;                          // u is now in the previous interval
    };

    auto mark_class = [&](int u){
        if(!info[u].visited) info[u].in_class->marked = true;
    };

    auto create_unmark = [&](int u){
        if(info[u].visited) return;
        auto cl = info[u].in_class;
        if(cl->marked){
            interval_list.emplace(cl, cl->start);
            cl->marked = false;
        }
    };

    auto pointer = ordering.begin();

    auto select_first = [&]() -> int {
        int pivot = *pointer;

        auto cl = info[pivot].in_class;
        if(next(cl->start) == next(cl)->start) {
            interval_list.erase(cl); // get rid of the singleton interval
        } else {
            cl->start++;
        }

        info[pivot].visited = true;
        return pivot;
    };

    while(pointer != ordering.end()) {
        int pivot = select_first();
        auto S = g.vertices[pivot].neighbors;
        for (auto u: S) {
            mark_class(u); // mark which intervals will be extracted from
        }
        for (auto u: S) {
            create_unmark(u); // create an interval prior to each marked interval
        }
        for (auto u: S) {
            extract(u); // move elements from S to created intervals
        }
        pointer = next(pointer);
    }

    return std::vector(ordering.begin(), ordering.end());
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
    std::cout << lexbfs_ordering(g, {3, 0, 1, 2, 4, 5});
}