# UMAP

UMAP is actually not that complicated. The hardest part is visualization.

It starts out with a collection of points, each represented by a D-dimensional vector.

For each point, a k-nearest-neighbors search is performed (k is a parameter to the visualization). The kth nearest neighbor is used to select a "bubble" around the point.

A weighted graph is then created, where each point becomes a vertex and an edge is created between two vertices if one falls inside of the other's "bubble". The weight is the distance between the two points, rescaled so that the boundary of bubbles are at a distance of 1.

The weight scaling is done to account for the fact that not all parts of the space are equally dense with meaningful points. This also often creates asymmetric distances between points (dist(a,b) != dist(b,a)), but that's not too big of a deal. Keep in mind that the point of UMAP is to approximately represent a high-dimensional space, not to do the impossible and represent it perfectly.


Once we have a graph, we need to do a force-directed graph visualization, which involves simulating springs between all points in the graph, and then applying a repulsive force so that points move futher apart.

UMAP usually only involves drawing the points, so there's no need to draw the edges of the graph.

I have a simple implementation of this here: https://github.com/charlesrosenbauer/GraphViz . Unfortunately though, naive implementations of this kind of visualization like mine have a strong tendency to get stuck in local minima that produce ugly, incomprehensible plots. A bit more engineering needs to go into this to make it work better.
