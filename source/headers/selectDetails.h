#ifndef SELECTDETAILS_H
#define SELECTDETAILS_H
// this is a comment
class selectDetails {
public:
    // distance to the selected point
    float distance;
    // was this block selected?
    bool isSelected;
    // what face was hit
    int face;
    //constructor
    selectDetails() {
        distance = 10000;
        isSelected = false;
        face = 0;
    }
};
#endif
