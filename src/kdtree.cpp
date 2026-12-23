#include "kdtree.h"
#include "geometry.h"

KDTree::KDTree() {
    root = nullptr;
    count = 0;
}

KDTree::~KDTree() {
    freeRec(root);
}

size_t KDTree::size() const {
    return count;
}

// The star's x, y or z, chosen by axis number (0, 1, 2)
static double coord(const Star& s, int axis) {
    if (axis == 0) return s.x;
    if (axis == 1) return s.y;
    return s.z;
}

// The axis on which stars[lo..hi] are spread out the most
static int widestAxis(const vector<Star>& stars, int lo, int hi) {
    int widest = 0;
    double bestSpread = -1;
    for (int axis = 0; axis < 3; axis++) {
        double low = coord(stars[lo], axis), high = low;
        for (int i = lo + 1; i <= hi; i++) {
            double v = coord(stars[i], axis);
            if (v < low) low = v;
            if (v > high) high = v;
        }
        if (high - low > bestSpread) { bestSpread = high - low; widest = axis; }
    }
    return widest;
}

// Quickselect: like quicksort, but only continues in the part that holds
// position mid. Afterwards stars[mid] is the median, smaller values are on
// its left and larger values are on its right.
static void placeMedian(vector<Star>& stars, int lo, int hi, int mid, int axis) {
    while (lo < hi) {
        double pivot = coord(stars[(lo + hi) / 2], axis);
        int i = lo, j = hi;
        while (i <= j) {
            while (coord(stars[i], axis) < pivot) i++;
            while (coord(stars[j], axis) > pivot) j--;
            if (i <= j) { swap(stars[i], stars[j]); i++; j--; }
        }
        if (mid <= j) hi = j;         // median is in the left part
        else if (mid >= i) lo = i;    // median is in the right part
        else return;                  // median is already in place
    }
}

// The median star becomes the node; the two halves become its subtrees
KDNode* KDTree::buildRec(vector<Star>& stars, int lo, int hi) {
    if (lo > hi) return nullptr;
    int axis = widestAxis(stars, lo, hi);
    int mid = (lo + hi) / 2;
    placeMedian(stars, lo, hi, mid, axis);

    KDNode* node = new KDNode;
    node->star = stars[mid];
    node->axis = axis;
    node->left = buildRec(stars, lo, mid - 1);
    node->right = buildRec(stars, mid + 1, hi);
    return node;
}

void KDTree::build(const vector<Star>& stars) {
    freeRec(root);
    vector<Star> copy = stars;    // placeMedian changes the order, so use a copy
    root = buildRec(copy, 0, (int)copy.size() - 1);
    count = stars.size();
}

void KDTree::nearestRec(const KDNode* node, const double q[3], int excludeId,
                        double& best, Star& result, bool& found) const {
    if (node == nullptr) return;

    double d = distSq(node->star, q[0], q[1], q[2]);
    if (node->star.id != excludeId && (!found || d < best)) {
        best = d;
        result = node->star;
        found = true;
    }

    // Search the query's own side first. The other side can only have a closer
    // star if the splitting plane is closer than the best star so far.
    double diff = q[node->axis] - coord(node->star, node->axis);
    const KDNode* nearSide = diff < 0 ? node->left : node->right;
    const KDNode* farSide = diff < 0 ? node->right : node->left;
    nearestRec(nearSide, q, excludeId, best, result, found);
    if (!found || diff * diff < best) nearestRec(farSide, q, excludeId, best, result, found);
}

bool KDTree::nearest(double x, double y, double z, Star& result, int excludeId) const {
    double q[3] = {x, y, z};
    double best = 0;
    bool found = false;
    nearestRec(root, q, excludeId, best, result, found);
    return found;
}

void KDTree::radiusRec(const KDNode* node, const double q[3], double r2, int excludeId,
                       vector<Star>& found) const {
    if (node == nullptr) return;
    if (node->star.id != excludeId && distSq(node->star, q[0], q[1], q[2]) <= r2)
        found.push_back(node->star);

    // Skip a side when the sphere does not reach across the splitting plane
    double diff = q[node->axis] - coord(node->star, node->axis);
    if (diff <= 0 || diff * diff <= r2) radiusRec(node->left, q, r2, excludeId, found);
    if (diff >= 0 || diff * diff <= r2) radiusRec(node->right, q, r2, excludeId, found);
}

vector<Star> KDTree::radiusSearch(double x, double y, double z, double r, int excludeId) const {
    double q[3] = {x, y, z};
    vector<Star> found;
    radiusRec(root, q, r * r, excludeId, found);
    return found;
}

void KDTree::freeRec(KDNode* node) {
    if (node == nullptr) return;
    freeRec(node->left);
    freeRec(node->right);
    delete node;
}
