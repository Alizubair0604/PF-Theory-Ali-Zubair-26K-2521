#include <math.h>
#include <stdio.h>
#include <stdlib.h>

enum ShapeType {
    SHAPE_DOT = 0,
    SHAPE_LINE = 1,
    SHAPE_TRIANGLE = 2,
    SHAPE_SQUARE = 3,
    SHAPE_RECTANGLE = 4
};

enum PropKind {
    PROP_AREA = 1,
    PROP_PERIM_LEN = 2,
    PROP_ORIGIN_DIST = 3
};

typedef struct {
    int type;
    float x;
    float y;
} Dot;

typedef struct {
    int type;
    float x1;
    float y1;
    float x2;
    float y2;
} Line;

typedef struct {
    int type;
    float x1;
    float y1;
    float x2;
    float y2;
    float x3;
    float y3;
} Triangle;

typedef struct {
    int type;
    float x;
    float y;
    float side;
} Square;

typedef struct {
    int type;
    float x;
    float y;
    float width;
    float height;
} Rectangle;

static float seg_len(float ax, float ay, float bx, float by) {
    return hypotf(bx - ax, by - ay);
}

static float min3(float a, float b, float c) {
    float m = (a < b) ? a : b;
    return (c < m) ? c : m;
}

float calculateProperty(void *shapePtr, int propertyType) {
    if (!shapePtr) {
        return 0.0f;
    }

    int kind = *(int *)shapePtr;

    switch (kind) {
        case SHAPE_DOT: {
            Dot *d = (Dot *)shapePtr;
            if (propertyType == PROP_ORIGIN_DIST) {
                return seg_len(d->x, d->y, 0.0f, 0.0f);
            }
            return 0.0f;
        }
        case SHAPE_LINE: {
            Line *ln = (Line *)shapePtr;
            if (propertyType == PROP_PERIM_LEN) {
                return seg_len(ln->x1, ln->y1, ln->x2, ln->y2);
            }
            if (propertyType == PROP_ORIGIN_DIST) {
                float d1 = seg_len(ln->x1, ln->y1, 0.0f, 0.0f);
                float d2 = seg_len(ln->x2, ln->y2, 0.0f, 0.0f);
                return (d1 < d2) ? d1 : d2;
            }
            return 0.0f;
        }
        case SHAPE_TRIANGLE: {
            Triangle *t = (Triangle *)shapePtr;
            float e1 = seg_len(t->x1, t->y1, t->x2, t->y2);
            float e2 = seg_len(t->x2, t->y2, t->x3, t->y3);
            float e3 = seg_len(t->x3, t->y3, t->x1, t->y1);
            if (propertyType == PROP_PERIM_LEN) {
                return e1 + e2 + e3;
            }
            if (propertyType == PROP_AREA) {
                float s = 0.5f * (e1 + e2 + e3);
                float val = s * (s - e1) * (s - e2) * (s - e3);
                return (val > 0.0f) ? sqrtf(val) : 0.0f;
            }
            if (propertyType == PROP_ORIGIN_DIST) {
                float d1 = seg_len(t->x1, t->y1, 0.0f, 0.0f);
                float d2 = seg_len(t->x2, t->y2, 0.0f, 0.0f);
                float d3 = seg_len(t->x3, t->y3, 0.0f, 0.0f);
                return min3(d1, d2, d3);
            }
            return 0.0f;
        }
        case SHAPE_SQUARE: {
            Square *sq = (Square *)shapePtr;
            if (propertyType == PROP_AREA) {
                return sq->side * sq->side;
            }
            if (propertyType == PROP_PERIM_LEN) {
                return 4.0f * sq->side;
            }
            if (propertyType == PROP_ORIGIN_DIST) {
                return seg_len(sq->x, sq->y, 0.0f, 0.0f);
            }
            return 0.0f;
        }
        case SHAPE_RECTANGLE: {
            Rectangle *rc = (Rectangle *)shapePtr;
            if (propertyType == PROP_AREA) {
                return rc->width * rc->height;
            }
            if (propertyType == PROP_PERIM_LEN) {
                return 2.0f * (rc->width + rc->height);
            }
            if (propertyType == PROP_ORIGIN_DIST) {
                return seg_len(rc->x, rc->y, 0.0f, 0.0f);
            }
            return 0.0f;
        }
        default:
            return 0.0f;
    }
}

int main(void) {
    Dot *d = (Dot *)malloc(sizeof(Dot));
    d->type = SHAPE_DOT;
    d->x = 6.0f;
    d->y = 8.0f;

    Line *ln = (Line *)malloc(sizeof(Line));
    ln->type = SHAPE_LINE;
    ln->x1 = 1.0f;
    ln->y1 = 1.0f;
    ln->x2 = 4.0f;
    ln->y2 = 5.0f;

    Triangle *tr = (Triangle *)malloc(sizeof(Triangle));
    tr->type = SHAPE_TRIANGLE;
    tr->x1 = 0.0f;
    tr->y1 = 0.0f;
    tr->x2 = 6.0f;
    tr->y2 = 0.0f;
    tr->x3 = 0.0f;
    tr->y3 = 4.0f;

    Square *sq = (Square *)malloc(sizeof(Square));
    sq->type = SHAPE_SQUARE;
    sq->x = 2.0f;
    sq->y = 2.0f;
    sq->side = 8.0f;

    Rectangle *rc = (Rectangle *)malloc(sizeof(Rectangle));
    rc->type = SHAPE_RECTANGLE;
    rc->x = 6.0f;
    rc->y = 8.0f;
    rc->width = 10.0f;
    rc->height = 4.0f;

    void *items[5] = {d, ln, tr, sq, rc};
    const char *names[5] = {"Dot", "Line", "Triangle", "Square", "Rectangle"};

    for (int i = 0; i < 5; i++) {
        printf("%s -> Area: %.2f | Perim/Len: %.2f | Origin Dist: %.2f\n",
               names[i],
               calculateProperty(items[i], PROP_AREA),
               calculateProperty(items[i], PROP_PERIM_LEN),
               calculateProperty(items[i], PROP_ORIGIN_DIST));
    }

    for (int i = 0; i < 5; i++) {
        free(items[i]);
    }
    return 0;
}