SetFactory("OpenCASCADE");

//Merge "test.step";

//Sphere(1) = {0,0,0,1};
//Box(2) = {-2,-2,-2,4,4,4};

Disk(1) = {0.5, 0.5, 0, 0.1};
Rectangle(2) = {0, 0, 0, 1, 1};

//Rectangle(1) = {0, 0, 0, 1, 1};
//Rectangle(2) = {1, 0.55, 0, 1, 1};

//BooleanDifference(3) = { Volume{2}; Delete; } { Volume{1}; };
//BooleanDifference(3) = { Surface{2}; Delete; } { Surface{1}; };
Coherence;

Mesh.CharacteristicLengthMax = 0.02;
