Mesh.MshFileVersion = 2.2;
Mesh.Algorithm = 6;

DefineConstant[ h = {0.05, Name "h"} ];

Point(1) = {0, 0, 0, h};
Point(2) = {1, 0, 0, h};
Point(3) = {1, 1, 0, h};
Point(4) = {0, 1, 0, h};
Line(1) = {1, 2};
Line(2) = {2, 3};
Line(3) = {3, 4};
Line(4) = {4, 1};

Curve Loop(1) = {1, 2, 3, 4};
Plane Surface(1) = {1};

Physical Curve("bas",    1) = {1};
Physical Curve("droite", 2) = {2};
Physical Curve("haut",   3) = {3};
Physical Curve("gauche", 4) = {4};
Physical Surface("domaine", 10) = {1};

