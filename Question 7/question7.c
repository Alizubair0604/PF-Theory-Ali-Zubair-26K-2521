#include <math.h>
#include <stdio.h>
#include <stdlib.h>

enum ShapeKind {
    KIND_DOT = 0,
    KIND_LINE = 1
};

enum MetricKind {
    METRIC_AREA = 1,
    METRIC_LENGTH = 2,
    METRIC_DIST_ORIGIN = 3
};

typedef struct {
    int type;
    double x;
    double y;
} Dot;

typedef struct {
    int type;
    double x1;
    double y1;
    double x2;
    double y2;
} Line;

float calculateProperty(void *shapePtr, int propertyType) {
    if (!shapePtr) {
        return 0.0f;
    }
    int tag = *(int *)shapePtr;
    if (tag == KIND_DOT) {
        Dot *pt = (Dot *)shapePtr;
        if (propertyType == METRIC_DIST_ORIGIN) {
            return (float)hypot(pt->x, pt->y);
        }
        return 0.0f;
    }
    if (tag == KIND_LINE) {
        Line *seg = (Line *)shapePtr;
        if (propertyType == METRIC_LENGTH) {
            return (float)hypot(seg->x2 - seg->x1, seg->y2 - seg->y1);
        }
        if (propertyType == METRIC_DIST_ORIGIN) {
            double d1 = hypot(seg->x1, seg->y1);
            double d2 = hypot(seg->x2, seg->y2);
            return (float)((d1 < d2) ? d1 : d2);
        }
        return 0.0f;
    }
    return 0.0f;
}

static double cross_2d(const Dot *o, const Dot *a, const Dot *b) {
    return (a->x - o->x) * (b->y - o->y) - (a->y - o->y) * (b->x - o->x);
}

static int cmp_dot(const void *p1, const void *p2) {
    const Dot *a = (const Dot *)p1;
    const Dot *b = (const Dot *)p2;
    if (a->x < b->x) {
        return -1;
    }
    if (a->x > b->x) {
        return 1;
    }
    if (a->y < b->y) {
        return -1;
    }
    if (a->y > b->y) {
        return 1;
    }
    return 0;
}

Line *computeConvexHull(const Dot *points, int n, int *hullEdgeCount) {
    *hullEdgeCount = 0;
    if (!points || n < 3) {
        return NULL;
    }

    Dot *sorted = (Dot *)malloc((size_t)n * sizeof(Dot));
    Dot *hull_pts = (Dot *)malloc((size_t)(2 * n) * sizeof(Dot));
    if (!sorted || !hull_pts) {
        free(sorted);
        free(hull_pts);
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        sorted[i] = points[i];
    }
    qsort(sorted, (size_t)n, sizeof(Dot), cmp_dot);

    int k = 0;
    for (int i = 0; i < n; i++) {
        while (k >= 2 && cross_2d(&hull_pts[k - 2], &hull_pts[k - 1], &sorted[i]) <= 0.0) {
            k--;
        }
        hull_pts[k++] = sorted[i];
    }

    int lower_sz = k;
    for (int i = n - 2; i >= 0; i--) {
        while (k > lower_sz && cross_2d(&hull_pts[k - 2], &hull_pts[k - 1], &sorted[i]) <= 0.0) {
            k--;
        }
        hull_pts[k++] = sorted[i];
    }

    int edge_cnt = (k > 1) ? (k - 1) : 0;
    Line *edges = NULL;
    if (edge_cnt > 0) {
        edges = (Line *)malloc((size_t)edge_cnt * sizeof(Line));
        if (edges) {
            for (int i = 0; i < edge_cnt; i++) {
                edges[i].type = KIND_LINE;
                edges[i].x1 = hull_pts[i].x;
                edges[i].y1 = hull_pts[i].y;
                edges[i].x2 = hull_pts[i + 1].x;
                edges[i].y2 = hull_pts[i + 1].y;
            }
            *hullEdgeCount = edge_cnt;
        }
    }

    free(sorted);
    free(hull_pts);
    return edges;
}

int main(void) {
    FILE *fp = fopen("points.txt", "r");
    if (!fp) {
        printf("Error: could not open points.txt\n");
        return 1;
    }

    int n = 0;
    if (fscanf(fp, "%d", &n) != 1 || n < 3) {
        printf("Error: need at least 3 points in points.txt\n");
        fclose(fp);
        return 1;
    }

    Dot *pts = (Dot *)malloc((size_t)n * sizeof(Dot));
    if (!pts) {
        printf("Error: memory allocation failed.\n");
        fclose(fp);
        return 1;
    }

    for (int i = 0; i < n; i++) {
        pts[i].type = KIND_DOT;
        if (fscanf(fp, " %lf , %lf", &pts[i].x, &pts[i].y) != 2) {
            printf("Error: malformed coordinate on point %d\n", i + 1);
            free(pts);
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);

    int edge_count = 0;
    Line *hull_edges = computeConvexHull(pts, n, &edge_count);
    if (!hull_edges || edge_count == 0) {
        printf("Could not form convex hull.\n");
        free(pts);
        return 1;
    }

    double perimeter = 0.0;
    printf("Convex Hull Edges (%d):\n", edge_count);
    for (int i = 0; i < edge_count; i++) {
        float len = calculateProperty(&hull_edges[i], METRIC_LENGTH);
        perimeter += (double)len;
        printf("Edge %d: (%.4f, %.4f) -> (%.4f, %.4f) | Length = %.4f\n",
               i + 1,
               hull_edges[i].x1, hull_edges[i].y1,
               hull_edges[i].x2, hull_edges[i].y2,
               len);
    }
    printf("Total Convex Hull Perimeter: %.4f\n", perimeter);

    free(hull_edges);
    free(pts);
    return 0;
}