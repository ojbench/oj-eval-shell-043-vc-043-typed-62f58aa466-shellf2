#include <bits/stdc++.h>
using namespace std;

namespace LIST {
struct NODE {
    int val;
    NODE* prev;
    NODE* next;
    NODE(int v = 0) : val(v), prev(nullptr), next(nullptr) {}
};

NODE *head = nullptr, *tail = nullptr;
int len = 0;

void Pre() {
    head = nullptr;
    tail = nullptr;
    len = 0;
}

NODE* move(int i) {
    if (i < 0 || i >= len) return nullptr;
    // Optimize traversal by choosing closer end
    if (i <= len / 2) {
        NODE* cur = head;
        for (int idx = 0; idx < i; ++idx) cur = cur->next;
        return cur;
    } else {
        NODE* cur = tail;
        for (int idx = len - 1; idx > i; --idx) cur = cur->prev;
        return cur;
    }
}

void insert(int i, int x) {
    // insert so that new node is at position i (0-based). i in [0, len]
    NODE* node = new NODE(x);
    if (len == 0) {
        // empty list, must be i == 0
        head = tail = node;
        len = 1;
        return;
    }
    if (i <= 0) {
        // insert before head
        node->next = head;
        head->prev = node;
        head = node;
        ++len;
        return;
    }
    if (i >= len) {
        // insert at end (after tail)
        node->prev = tail;
        tail->next = node;
        tail = node;
        ++len;
        return;
    }
    // insert before the node at index i
    NODE* cur = move(i);
    // cur is not null because 0 < i < len
    node->next = cur;
    node->prev = cur->prev;
    if (cur->prev) cur->prev->next = node;
    cur->prev = node;
    if (i == 0) head = node; // safety, though handled above
    ++len;
}

void remove(int i) {
    if (len == 0 || i < 0 || i >= len) return; // invalid, ignore
    if (len == 1) {
        delete head;
        head = tail = nullptr;
        len = 0;
        return;
    }
    if (i == 0) {
        NODE* del = head;
        head = head->next;
        head->prev = nullptr;
        delete del;
        --len;
        return;
    }
    if (i == len - 1) {
        NODE* del = tail;
        tail = tail->prev;
        tail->next = nullptr;
        delete del;
        --len;
        return;
    }
    NODE* cur = move(i);
    if (!cur) return; // safety
    NODE* p = cur->prev;
    NODE* n = cur->next;
    if (p) p->next = n;
    if (n) n->prev = p;
    delete cur;
    --len;
}

int Get_length() { return len; }

int Query(int i) {
    if (i < 0 || i >= len) return -1;
    NODE* cur = move(i);
    return cur ? cur->val : -1;
}

void Print() {
    if (len == 0) {
        cout << -1 << '\n';
        return;
    }
    NODE* cur = head;
    bool first = true;
    while (cur) {
        if (!first) cout << ' ';
        cout << cur->val;
        first = false;
        cur = cur->next;
    }
    cout << '\n';
}

void Clear() {
    NODE* cur = head;
    while (cur) {
        NODE* nxt = cur->next;
        delete cur;
        cur = nxt;
    }
    head = tail = nullptr;
    len = 0;
}

} // namespace LIST

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    int op, x, p, ans;
    LIST::Pre();
    for (int _ = 0; _ < n; ++_) {
        cin >> op;
        switch (op) {
            case 0:
                ans = LIST::Get_length();
                cout << ans << '\n';
                break;
            case 1:
                cin >> p >> x;
                LIST::insert(p, x);
                break;
            case 2:
                cin >> p;
                ans = LIST::Query(p);
                cout << ans << '\n';
                break;
            case 3:
                cin >> p;
                LIST::remove(p);
                break;
            case 4:
                LIST::Print();
                break;
            default:
                // ignore unknown ops
                break;
        }
    }
    LIST::Clear();
    return 0;
}
