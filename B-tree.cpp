#include <iostream>
#define N 3

class BNode {
private:
    int* var;
    int elem;
    BNode** child;
    BNode* par;     //parent
    bool leaf;
public:
    BNode() {
        var = new int[2*N+1];
        elem = 0;
        child = new BNode*[2*N+2];
        for(int i = 0; i<2*N+1; i++) {
            var[i] = 0;
            child[i] = NULL;
        }
        child[2*N+1] = NULL;
        par = NULL;
        leaf = 1;
    }
    ~BNode() {
        delete[] var;
        delete[] child;
    }
    
    BNode* seek(int num, int& res) {
        // returns the node that num is in and writes its index into res. If the element is not in the tree, returns NULL, res unchanged
        if (num < var[0]) {
            if (leaf) { return NULL; }
            else { return child[0]->seek(num, res); }
        }
        for (int i = 0; i<elem-1; i++) {
            if (num==var[i]) {
                res = i;
                return this;
            }
            if ((num > var[i])&&(num < var[i+1])) {
                if (leaf) { return NULL; }
                else { return child[i]->seek(num, res); }
            }
        }
        if (num==var[elem-1]) {
            res = elem-1;
            return this;
        }
        if (num > var[elem-1]) {
            if (leaf) { return NULL; }
            else { return child[elem]->seek(num, res); }
        }
        std::cout << "shit went wrong in seek" << std::endl;
        return NULL;
    }
    BNode* add_place(int num, int& res) {
        // returns the node to which num should be added
        //std::cout << num << std::endl;
        if (num < var[0]) {
            //std::cout << "go left" << std::endl;
            if (leaf) { res = 0; return this; }
            else { /*std::cout << "go down" << std::endl;*/ return child[0]->add_place(num, res); }
        }
        for (int i = 0; i<elem-1; i++) {
            if ((num >= var[i])&&(num < var[i+1])) {
                if (leaf) { res = i+1; return this; }
                else { return child[i]->add_place(num, res); }
            }
        }
        if (num >= var[elem-1]) {
            if (leaf) { res = elem; return this; }
            else { return child[elem]->add_place(num, res); }
        }
        std::cout << "shit went wrong in add_place" << std::endl;
        return NULL;
    }
    
    friend void print_tree(BNode* ver, int tab = 0);   // prints the tree in a vertical format, tabulation representing depth into the tree; tab is starting tabulation
    friend void sprint_tree(BNode* ver, int tab = 0);        // prints the whole tree ver is in, rather than only the subtree in ver
    friend void add(BNode* root, int num);
    friend void reord_over(BNode* issue);

    friend BNode* create1();     // creates a small tree for testing purposes. Made friend for easier implementation. Returns root
    friend BNode* create2();     // creates a tree with a full node
    friend BNode* create3();     // creates a tree with a full bottom layer
    friend BNode* create4();     // creates a completely full tree
};


void print_tree(BNode* ver, int tab) {
    //std::cout << "start" << std::endl;
    for (int i = 0; i < ver->elem; i++) {
        //  std::cout << "cycle" << std::endl;
        if (!(ver->leaf)) { print_tree((ver->child)[i], tab + 1); }
        for (int j = 0; j < tab; j++) { std::cout << "    "; }
        std::cout << (ver->var)[i] << std::endl;
    }
    if (!(ver->leaf)) { print_tree((ver->child)[ver->elem], tab + 1); }
}


void sprint_tree(BNode* ver, int tab) {
    BNode* root = ver;
    while (root->par != NULL) { root = root->par; }
    print_tree(root, tab);
}


void add(BNode* root, int num) {
    int ind;
    BNode* place = root->add_place(num, ind);
    //print_tree(place, 0);
    //std::cout << ind << std::endl;
    for (int i = 2*N-1; i > ind-1; i--) {
        //std::cout << i << std::endl;
        (place->var)[i+1] = (place->var)[i];
    }
    (place->var)[ind] = num;
    place->elem += 1;
    //print_tree(place, 0);
    if ((place->elem) == 2*N+1) {
        reord_over(place);
    }
}

void reord_over(BNode* issue) {
    BNode* parent = issue->par;
    bool v = 0;
    
    for (int i = 0; i<(parent->elem)+1; i++) {
        if (((parent->child)[i]->elem) < 2*N) { v = 1; break; }
    }
    if (v) {    // there is a child with less than 2N elements
        int tot = parent->elem;
        int* total;
        BNode** total_c;
        for (int i = 0; i < (parent->elem)+1; i++) {
            tot += (parent->child)[i]->elem;
        }
        total = new int[tot];
        total_c = new BNode*[tot+1];
        int pos = 0;
        for (int i = 0; i<(parent->elem)+1; i++) {
            for (int j = 0; j<(parent->child)[i]->elem; j++) {
                total[pos] = ((parent->child)[i]->var)[j];
                total_c[pos] = ((parent->child)[i]->child)[j];
                pos++;
            }
            if (i != parent->elem) { total[pos] = (parent->var)[i]; }
            total_c[pos] = ((parent->child)[i]->child)[(parent->child)[i]->elem];
            pos++;
        }
        
        int size;
        int rem;
        bool flag = 1;
        for (size = N; size <= 2 * N; size++) {
            rem = tot - (size + 1) * (parent->elem);
            if ((rem >= N) && (rem <= 2 * N)) { flag = 0; break; }
        }
        if (flag) { std::cout << "shit went wrong in reord_over for v=1" << std::endl; return; }

        pos = 0;
        for (int i = 0; i < parent->elem; i++) {
            (parent->child)[i]->elem = size;
            for (int j = 0; j < size; j++) {
                ((parent->child)[i]->var)[j] = total[pos];
                ((parent->child)[i]->child)[j] = total_c[pos];
                pos++;
            }
            ((parent->child)[i]->child)[size] = total_c[pos];
            (parent->var)[i] = total[pos];
            pos++;
        }
        (parent->child)[parent->elem]->elem = rem;
        for (int j = 0; j < rem; j++) {
            ((parent->child)[parent->elem]->var)[j] = total[pos];
            ((parent->child)[parent->elem]->child)[j] = total_c[pos];
            pos++;
        }
        ((parent->child)[parent->elem]->child)[rem] = total_c[pos];
    }
    else {      // there isn't
        int ind;
        for (int i = 0; i < (parent->elem)+1; i++) {
            if ((parent->child)[i] == issue) { ind = i; break; }
        }
        for (int i = 2*N-1; i > ind-1; i--) {
            (parent->var)[i+1] = (parent->var)[i];
        }
        for (int i = 2*N; i > ind; i--) {
            (parent->child)[i+1] = (parent->child)[i];
        }
        (parent->var)[ind] = (issue->var)[N];
        
        BNode* extra = new BNode;
        extra->elem = N;
        for (int i = 0; i < N; i++) {
            (extra->var)[i] = (issue->var)[i+N+1];
            (extra->child)[i] = (issue->child)[i+N+1];
        }
        (extra->child)[N] = (issue->child)[2*N+1];
        extra->par = parent;
        extra->leaf = issue->leaf;
        issue->elem = N;
        (parent->child)[ind+1] = extra;
        parent->elem += 1;
        
        if (parent->elem == 2*N+1) {
            if (parent->par != NULL) { reord_over(parent); }
            else {
                BNode* root = new BNode;
                root->elem = 1;
                root->leaf = 0;
                (root->var)[0] = (parent->var)[N];
                (root->child)[0] = parent;
                parent->par = root;
                BNode* sec = new BNode;
                (root->child)[1] = sec;
                sec->elem = N;
                for (int i = 0; i < N; i++) {
                    (sec->var)[i] = (parent->var)[i+N+1];
                    (sec->child)[i] = (parent->child)[i+N+1];
                }
                (sec->child)[N] = (parent->child)[2*N+1];
                sec->par = root;
                sec->leaf = parent->leaf;
                parent->elem = N;
            }
        }
    }
}

/*
Thankfully we agreed that it's okay for me to describe the deleting procedure in words,
because the adding procedure was almost 100 lines long and tedious to rewrite.
The deleting procedure is the same but in the opposite direction:
1) Find the element to be deleted with seek; throw an error if it's not in the tree
2) Remove it from its node by shifting the node's elements and children after it 1 to the left and reducing elem by 1
3) If now elem == N-1, run reord_under on the node
reord_under is like reord_over but in the opposite direction:
4) If there is a node with elem > N, run the reorganising procedure from reord_over (case v == 1) verbatim
5) Else, take a neighbour of the node in node->par->child (left or right, whichever exists), and merge it with the node
5.1) That is done by taking the left one of them in node->par->child, adding the element of node->par->elem between them to its end,
        then adding all elements of the right one to the end,
        then deleting the right one and shifting all elements and children of node->par 1 to the left to delete the shifted elements, and decreasing node->par->elem by 1.
6) If now node->par->elem == N-1 and it's not the root (that is, it has a parent), repeat the procedure from 5) for it
7) If node->par is the root and it now has 0 elements, merge the root ind its two (in this case there can only be two) children similarly to 5.1) and declare that the new root.
*/


BNode* create1() {
    BNode* root = new BNode;
    BNode* ver1 = new BNode;
    BNode* ver2 = new BNode;
    root->elem = 1;
    ver1->elem = 1;
    ver2->elem = 1;
    (root->var)[0] = 5;
    (ver1->var)[0] = 3;
    (ver2->var)[0] = 7;
    (root->child)[0] = ver1;
    (root->child)[1] = ver2;
    root->leaf = 0;
    ver1->par = root;
    ver2->par = root;
    return root;
}


BNode* create2() {
    BNode* root = new BNode;
    BNode* ver1 = new BNode;
    BNode* ver2 = new BNode;
    root->elem = 1;
    ver1->elem = 2*N;
    ver2->elem = 1;
    (root->var)[0] = 2*N+2;
    for (int i = 0; i < 2*N; i++) { (ver1->var)[i] = i + 1; }
    (ver2->var)[0] = 2*N+3;
    (root->child)[0] = ver1;
    (root->child)[1] = ver2;
    root->leaf = 0;
    ver1->par = root;
    ver2->par = root;
    return root;
}


BNode* create3() {
    BNode* root = new BNode;
    BNode* ver1 = new BNode;
    BNode* ver2 = new BNode;
    root->elem = 1;
    ver1->elem = 2 * N;
    ver2->elem = 2 * N;
    (root->var)[0] = 2 * N + 2;
    for (int i = 0; i < 2 * N; i++) { (ver1->var)[i] = i + 1; }
    for (int i = 0; i < 2 * N; i++) { (ver2->var)[i] = i + 2 * N + 3; }
    (root->child)[0] = ver1;
    (root->child)[1] = ver2;
    root->leaf = 0;
    ver1->par = root;
    ver2->par = root;
    return root;
}


BNode* create4() {
    BNode* root = new BNode;
    BNode* ex;
    root->elem = 2 * N;
    root->leaf = 0;
    for (int i = 0; i < 2 * N; i++) {
        (root->var)[i] = 7 * i + 8;
    }
    for (int i = 0; i < 2 * N + 1; i++) {
        ex = new BNode;
        ex->elem = 2 * N;
        ex->par = root;
        (root->child)[i] = ex;
        for (int j = 0; j < 2 * N; j++) {
            (ex->var)[j] = 2 + 7 * i + j;
            if (i == 0) { (ex->var)[j] -= 1; }
        }
    }
    return root;
}


int main() {
    std::cout << "Example for N=3, which is already obscenely long" <<std::endl << "Test 1, unfull tree:" << std::endl;
    BNode* start = create1();
    sprint_tree(start);
    std::cout << "--------" << std::endl << "Adding 1:" << std::endl;
    add(start, 1);
    sprint_tree(start);
    std::cout << "--------" << std::endl << "Test 2, 1 full node:" << std::endl;
    start = create2();
    sprint_tree(start);
    std::cout << "---------" << std::endl << "Adding " << 2 * N + 1 << ":" << std::endl;
    add(start, 2 * N + 1);
    sprint_tree(start);
    std::cout << "--------" << std::endl << "Test 3, full bottom layer:" << std::endl;
    start = create3();
    sprint_tree(start);
    std::cout << "---------" << std::endl << "Adding " << 2 * N + 1 << ":" << std::endl;
    add(start, 2 * N + 1);
    sprint_tree(start);
    std::cout << "--------" << std::endl << "Test 4, full tree:" << std::endl;
    start = create4();
    sprint_tree(start);
    std::cout << "---------" << std::endl << "Adding " << 2 * N + 1 << ":" << std::endl;
    add(start, 2 * N + 1);
    sprint_tree(start);

    return 0;
}
