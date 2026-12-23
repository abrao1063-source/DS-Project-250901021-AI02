#pragma once
#include <vector>
#include "star_loader.h"
using namespace std;

// One node of the KD-tree. Every node holds one star.
struct KDNode {
    Star star;
    int axis;        // the axis this node splits on: 0 = x, 1 = y, 2 = z
    KDNode* left;    // stars with a smaller (or equal) value on that axis
    KDNode* right;   // stars with a larger (or equal) value on that axis
};

class KDTree {
private:
    KDNode* root;
    size_t count;

    // Recursive helpers. q[0], q[1], q[2] are the x, y, z of the query point.
    KDNode* buildRec(vector<Star>& stars, int lo, int hi);
    void nearestRec(const KDNode* node, const double q[3], int excludeId,
                    double& best, Star& result, bool& found) const;
    void radiusRec(const KDNode* node, const double q[3], double r2, int excludeId,
                   vector<Star>& found) const;
    void freeRec(KDNode* node);

public:
    KDTree();
    ~KDTree();
    KDTree(const KDTree&) = delete;
    KDTree& operator=(const KDTree&) = delete;
    void build(const vector<Star>& stars);
    size_t size() const;
    // Closest star to a point. Skips the star whose id is excludeId.
    bool nearest(double x, double y, double z, Star& result, int excludeId = -1) const;
    // All stars within distance r of a point. Skips excludeId.
    vector<Star> radiusSearch(double x, double y, double z, double r, int excludeId = -1) const;
};
