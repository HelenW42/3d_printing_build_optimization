#import "@preview/charged-ieee:0.1.4": ieee

#show: ieee.with(
  title: [Optimizing 3D Printing Build Orientation to Minimize Printed Support],
  abstract: [
    The
  ],
  authors: (
    (
      name: "Helen Wilson",
      email: "wilsoh@rpi.edu",
      organization: "Rensselaer Polytechnic Institute",
      location: [Troy, New York, USA]
    ),
  ),
  index-terms: ("Additive Manufacturing", "3D Printing"),
)

= Motivation


= Related Work

= Support Generation
In order to optimize the mesh orientation to minimize support volume, an accurate measurement of the supports required for a particular orientation is necessary. There are measurements of support requirements that do not require the actual calculation of supports, such as total number of faces requiring support, or total surface area of faces requiring suport. Unfortunately, while these can be a good heuristic in some cases, none of them is sufficient to determine the optimal orientation. As such, I implemented an algorithm to determine the volume of supports required for a particular orientation of the input mesh (described below).
== Support Requirement Calculation
A face in the mesh is determined to be an overhang if its outward normal makes an angle of more than $45 degree$ with the positive $z$-axis. This is a constant time calculation for all faces in the mesh. Thus, to determine the support volume, it is necessary to loop over every face in the mesh and determine the volume of supports required for.
== Ray-Casting Approach for Support Volume Approximation
For faces solely overhanging the print bed, the support calculation is simple: form a triangular prism defined by the face and the face's projection onto the $x y$-plane. However, for most meshes, the faces partly or wholly overhang other parts of the mesh. In this case, the triangular prism method is highly inaccurate. To detect whether a face overlaps other faces,  
#figure(
    image("face_grid_overlap.png", width: 60%),
    caption: [Query ray source generation]
)

== BVH Implementation

== Voxel Support Column Generation

= Orientation Optimization
== Support Column Generation and BVH Querying with Rotation and Translation

== Convex Hull Algorithm

= Results
== Minimal Orientation of Various Meshes

== Volume Required for Various Faces on the Convex Hull

= Conclusions


= Future Work
== Support Volume as a Function of the Convex Hull Face Normal

== Local and Global Minima of the Supports Volume Function

