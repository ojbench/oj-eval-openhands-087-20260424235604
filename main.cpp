#include <bits/stdc++.h>
using namespace std;

static inline long long last_ball_leaf_index(int D, long long n){
    long long node = 1; // heap index, root
    for(int level = 1; level < D; ++level){
        if(n % 2 == 1){
            node = node * 2; // go left
            n = (n + 1) / 2;
        }else{
            node = node * 2 + 1; // go right
            n = n / 2;
        }
    }
    return node;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n; int D;
    if(!(cin >> D >> n)) return 0;

    // compute final position of nth ball
    long long final_pos = last_ball_leaf_index(D, n);

    // compute leaf states after n balls: 1=open if odd balls reached the leaf
    int leaves = 1 << (D - 1); // number of leaves in a perfect tree of depth D
    vector<int> leaf_open(leaves, 0);

    struct Node { int depth; long long balls; int left_idx, right_idx; int leaf_l, leaf_r; };
    // We'll do iterative stack to avoid recursion
    // We'll identify leaves by their left-to-right index from 0..leaves-1
    vector<Node> st;
    st.push_back({1, n, -1, -1, 0, leaves-1});
    while(!st.empty()){
        Node cur = st.back(); st.pop_back();
        if(cur.depth == D){
            // this corresponds to a single leaf range
            // compute which exact index: at depth D, range size is 1
            int idx = cur.leaf_l; // single index
            // toggle cur.balls times -> open if odd
            if(cur.balls & 1LL) leaf_open[idx] = 1; // starting from closed
            else leaf_open[idx] = 0;
        }else{
            long long L = (cur.balls + 1) / 2; // ceil
            long long R = cur.balls / 2;       // floor
            int mid = (cur.leaf_l + cur.leaf_r) >> 1;
            // push right then left to process left first (order not important)
            st.push_back({cur.depth + 1, R, -1, -1, mid + 1, cur.leaf_r});
            st.push_back({cur.depth + 1, L, -1, -1, cur.leaf_l, mid});
        }
    }

    cout << final_pos << '\n';
    for(int i = 0; i < leaves; ++i){
        if(i) cout << ' ';
        cout << leaf_open[i];
    }
    cout << '\n';
    return 0;
}
