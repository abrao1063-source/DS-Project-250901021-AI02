#include "kdtree.h"
#include "geometry.h"
#include <algorithm>
#include <cmath>

// ── construction ──────────────────────────────────────────────────────────────

KDTree::KDTree() : root(nullptr), count(0) {}

// Choose the axis with the widest spread so splits are as even as possible.
static int widestAxis(const vector<Star>& stars, int lo, int hi) {
    double minX = stars[lo].x, maxX = stars[lo].x;
    double minY = stars[lo].y, maxY = stars[lo].y;
    double minZ = stars[lo].z, maxZ = stars[lo].z;
    for (int i = lo + 1; i < hi; i++) {
        if (stars[i].x < minX) minX = stars[i].x;
        if (stars[i].x > maxX) maxX = stars[i].x;
        if (stars[i].y < minY) minY = stars[i].y;
        if (stars[i].y > maxY) maxY = stars[i].y;
        if (stars[i].z < minZ) minZ = stars[i].z;
        if (stars[i].z > maxZ) maxZ = stars[i].z;
    }
    double dx = maxX - minX, dy = maxY - minY, dz = maxZ - minZ;
    if (dx >= dy && dx >= dz) return 0;
    if (dy >= dz)             return 1;
    return 2;
}

KDNode* KDTree::buildRec(vector<Star>& stars, int lo, int hi, int depth) {
    if (lo >= hi) return nullptr;

    int axis = widestAxis(stars, lo, hi);
    int mid  = (lo + hi) / 2;

    // Partial sort so the median star lands at index mid.
    if (axis == 0)
        nth_element(stars.begin() + lo, stars.begin() + mid, stars.begin() + hi,
                    [](const Star& a, const Star& b){ return a.x < b.x; });
    else if (axis == 1)
        nth_element(stars.begin() + lo, stars.begin() + mid, stars.begin() + hi,
                    [](const Star& a, const Star& b){ return a.y < b.y; });
    else
        nth_element(stars.begin() + lo, stars.begin() + mid, stars.begin() + hi,
                    [](const Star& a, const Star& b){ return a.z < b.z; });

    KDNode* node = new KDNode;
    node->star   = stars[mid];
    node->axis   = axis;
    node->left   = buildRec(stars, lo,      mid,  depth + 1);
    node->right  = buildRec(stars, mid + 1, hi,   depth + 1);
    return node;
}

void KDTree::build(const vector<Star>& stars) {
    freeRec(root);
    root  = nullptr;
    count = stars.size();
    if (stars.empty()) return;
    vector<Star> tmp(stars);           // working copy: nth_element rearranges in place
    root = buildRec(tmp, 0, (int)tmp.size(), 0);
}

size_t KDTree::size() const { return count; }

// ── nearest neighbour ─────────────────────────────────────────────────────────

void KDTree::nearestRec(const KDNode* node,
                        double x, double y, double z,
                        int excludeId,
                        double& bestDist, Star& bestStar, bool& found) const {
    if (node == nullptr) return;

    if (node->star.id != excludeId) {
        double d = distSq(node->star, x, y, z);
        if (!found || d < bestDist) {
            bestDist = d;
            bestStar = node->star;
            found    = true;
        }
    }

    // Which side of the splitting plane is the query point on?
    double qv, nv;
    if      (node->axis == 0) { qv = x; nv = node->star.x; }
    else if (node->axis == 1) { qv = y; nv = node->star.y; }
    else                      { qv = z; nv = node->star.z; }

    double diff   = qv - nv;             // signed distance to the plane
    KDNode* near  = diff <= 0 ? node->left  : node->right;
    KDNode* far   = diff <= 0 ? node->right : node->left;

    nearestRec(near, x, y, z, excludeId, bestDist, bestStar, found);

    // Only cross to the far side if the splitting plane is closer than the best
    // distance found so far.
    if (!found || diff * diff < bestDist)
        nearestRec(far, x, y, z, excludeId, bestDist, bestStar, found);
}

bool KDTree::nearest(double x, double y, double z, Star& result, int excludeId) const {
    bool   found    = false;
    double bestDist = 0;
    nearestRec(root, x, y, z, excludeId, bestDist, result, found);
    return found;
}

// ── radius search ─────────────────────────────────────────────────────────────

void KDTree::radiusRec(const KDNode* node,
                       double x, double y, double z,
                       double r2, int excludeId,
                       vector<Star>& found) const {
    if (node == nullptr) return;

    if (node->star.id != excludeId && distSq(node->star, x, y, z) <= r2)
        found.push_back(node->star);

    double qv, nv;
    if      (node->axis == 0) { qv = x; nv = node->star.x; }
    else if (node->axis == 1) { qv = y; nv = node->star.y; }
    else                      { qv = z; nv = node->star.z; }

    double diff = qv - nv;

    // Always search the near side.
    // Search the far side only if the sphere reaches across the plane.
    KDNode* near = diff <= 0 ? node->left  : node->right;
    KDNode* far  = diff <= 0 ? node->right : node->left;

    radiusRec(near, x, y, z, r2, excludeId, found);
    if (diff * diff <= r2)
        radiusRec(far, x, y, z, r2, excludeId, found);
}

vector<Star> KDTree::radiusSearch(double x, double y, double z, double r, int excludeId) const {
    vector<Star> found;
    radiusRec(root, x, y, z, r * r, excludeId, found);
    return found;
}

// ── cleanup ───────────────────────────────────────────────────────────────────

void KDTree::freeRec(KDNode* node) {
    if (node == nullptr) return;
    freeRec(node->left);
    freeRec(node->right);
    delete node;
}

KDTree::~KDTree() {
    freeRec(root);
}
