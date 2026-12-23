#pragma once
#include <vector>
#include "star_loader.h"
using namespace std;

// One node in the KD-tree.
// Internal nodes split space on one axis; leaves hold a single star.
struct KDNode {
    Star star;       // the star stored at this node
    KDNode* left;    // subtree with smaller values on the split axis
    KDNode* right;   // subtree with larger  values on the split axis
    int axis;        // 0 = x, 1 = y, 2 = z
};

class KDTree {
private:
    KDNode* root;
    size_t count;

    // Recursively build a balanced subtree from stars[lo..hi).
    // Splits on the widest axis at each level and places the median star at the node.
    KDNode* buildRec(vector<Star>& stars, int lo, int hi, int depth);

    // Recursively search for the nearest star.
    void nearestRec(const KDNode* node,
                    double x, double y, double z,
                    int excludeId,
                    double& bestDist, Star& bestStar, bool& found) const;

    // Recursively collect all stars within radius r.
    void radiusRec(const KDNode* node,
                   double x, double y, double z,
                   double r2, int excludeId,
                   vector<Star>& found) const;

    void freeRec(KDNode* node);

public:
    KDTree();
    ~KDTree();
    KDTree(const KDTree&) = delete;
    KDTree& operator=(const KDTree&) = delete;

    // Build the tree from a vector of stars.
    void build(const vector<Star>& stars);

    size_t size() const;

    // Closest star to a point. Skips the star whose id is excludeId.
    bool nearest(double x, double y, double z, Star& result, int excludeId = -1) const;

    // All stars within distance r of a point. Skips excludeId.
    vector<Star> radiusSearch(double x, double y, double z, double r, int excludeId = -1) const;
};
