// Geometry in normalized world coordinates. +Z faces the rear aisle, +Y is up.
#include "beats.h"
constexpr float railTravel=.476f, crossZ=.223f, handleZ=.050f;
constexpr float stopAt=crossZ-handleZ-.011f;
constexpr float trayY=.409f;
struct Layout {
    float t,dz,route,warn,clear,focusBlue,scope;
    Layout(float now) {
        t=min(now,finish_end);
        float try1=s(first_start,first_end,t)-s(reset_start,reset_end,t);
        dz=stopAt*try1 + railTravel*s(second_start,second_end,t);
        route=sm(reroute_start,reroute_end,t);
        warn=s(first_end-.19f,first_end+.10f,t)*s(reset_start+.10f,reset_start-.25f,t);
        clear=s(second_end-.38f,second_end+.05f,t);
        focusBlue=s(blue_start-.28f,blue_start+.14f,t)*s(blue_end,blue_end-.48f,t);
        scope=s(scope_start-.36f,scope_start+.26f,t);
    }
    float bundleX()const{return m(.014f,-.352f,route);}
    float bundleZ()const{return m(crossZ,.126f,route);}
};
