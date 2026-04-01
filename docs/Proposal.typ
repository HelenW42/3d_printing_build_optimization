#let fig1-2-3 = figure(
  // placement: auto,
  table(
  columns: (auto, auto, auto),
  align: (center + bottom),
  stroke: none,
  figure(
    image("spaghetti_table.png", width:100%),
    caption: [print quality on a face with an overhang angle of 90$degree$]
  ),
  figure(
    image("overhang_test.png", width:100%),
    caption: [print quality drops as overhang increases]
  ),
  figure(
  image("Dachshund.jpg", width: 100%),
  caption: [model printed with supports]
)
))

#align(center, block[#text(20pt)[
  Computational Geometry\
  Final Project Proposal\ ]
  #text(18pt)[
  Helen Wilson\ 
]])

= Summary
#fig1-2-3
3D printing is a form of additive manufacturing where a CAD model is "sliced" into thin layers, a 3D printer then heats up and extrudes material in thin lines onto a flat bed (called a print bed) to form these layers. Once a layer is fully printed, the print head rises slightly and prints the next layer over the top of the other one. If, for a certain face of the mesh, the angle it forms with the horizontal is such that the printer is extruding mostly over open air, that face cannot be printed cleanly, as seen in Figures 1 and 2.
Models with such overhangs require support structures to ensure the above effects do not occur (Fig. 3). While these supports ensure the model can be 3D printed, they require more time to print, more time and effort in post-processing to remove spports, and increases the material used in printing. It is possible, for some meshes, that an alternative orientation of the model requires a smaller volume of supports. As such, it is advantageous to determine the orientation requiring the least amount of supports. My goal with this project is to be able to determine, for some triangle mesh (STL file format) of a CAD model, the print orientation for that model requiring the least amount of supports. Once computed, I will output the rotated mesh as a new STL file. 
= Timeline
#table(
  columns: (1fr, 3.5fr, 3.5fr),
  inset: 10pt,
  table.header(
    align(center + horizon)[*Time*],align(center + horizon)[*Required Tasks*],align(center + horizon)[*Optional Tasks*]
  ),
  align(center + horizon)[Week 1], [
    - Find benchmarking meshes\ 
      - Simple overhang (L-shape)
      - Curved shapes
      - Slanted shapes
      - (For a later part of the project) shapes with overhangs not over the print bed
    - Read STL files to CGAL Surface Mesh
    - Determine whether the angle between the mesh face and the plane of the print bed means the face needs supports, using 45$degree$ as the printable threshold overhang angle (PTOA)\
    - Calculate the volume between a mesh face and the print bed for all faces beyond the PTOA 
    - Display the results (volume of supports required, surface mesh and support mesh, percentage of mesh requiring support, etc.) ], [],
  align(center + horizon)[Week 2], [
    - Determine the optimal build angle by a brute force strategy of orienting the mesh by putting a particular face on the convex hull of the mesh flush up against the print bed and calculating the total volume of supports, choosing the mesh with the least volume supports
  ], [],
  align(center + horizon)[Week 3], [
    - Improve the optimization algorithm, possible approaches could include:
      - Maximizing the number of faces not requiring support by defining for each face regions of a unit sphere such that when the mesh is rotated to an orientation in that zone the angle of the surface normal is within the PTOA.
      - Find a faster way of approximating the amount of supports needed in order to define an objective function dependant on the rotation of the mesh 
  ], [
    - Determine the support volume for faces overhanging other parts of the mesh
  ],
  align(center + horizon)[Week 4], [
    - Continue improving the optimization algorithm
  ], [
      ],
  align(center + horizon)[Week 5], [ - Write final report], [
    - Determine better supports (not just using total volume under the faces, similar to the supports created by the open source slicer, *slic3r*)
  ],
)
= Resources
== Resource 1
Das, Paramita, Kunal Mhapsekar, et al. “Selection of build orientation for optimal support structures and minimum part errors in additive manufacturing.” Computer-Aided Design and Applications, vol. 14, no. sup1, 18 May 2017, pp. 1–13, https://doi.org/10.1080/16864360.2017.1308074.

This paper describes methods of finding the optimal build angle of a CAD model represented as a triangle mesh. It takes into account the effects of orientation on quantity of support material, as well as on surface accuracy (that being how well the printed surface conforms to the CAD model). The paper splits surface accuracy into four distinct types: flatness error, cylindricity error, perpendicularity error, and parallelism error. Flatness error can be intuitively understood as how mush points on a printed surface vary from the plane they are supposed to be on. Cylindricity error can be understood similarly as how much points vary from the cylinder they are on (fun fact, cylindricity tolerance measurement seems to be a good application of the "smallest annulus" problem from class, being the 3D equivalent of smallest torroid bounding a set of points, see Fig. 4). Perpendicularity and parallelism error are how well the printed shape keeps the perpendicularity and parallelism from the CAD file. To calculate the amount of support material needed for a given orientation, the paper determines whether a particular face needs support using the heuristic of that face making an angle less than 45$degree$ with the horizontal. It then locally converts the mesh into a voxel representation and traverses that representation, adding voxels below the face until it reaches the voxels of the face below. When optimizing for support structures, the paper not only takes the volume into accounts, but also the contact area of the supports and the removability of said supports. Taking all these constraints into account, the paper defined an objective function defined by the support volume, contact area, and removability (given as a percentage score), and a set of constraints defined by the flatness, cylindricity, perpendicularity, and parallelism error. It then the system for the rotation given as an $(alpha, beta)$ where $alpha$ is the rotation about the $x$-axis, and $beta$ is the rotation about the $y$-axis.

I believe I can adapt this paper's optimization function to only take into account the supports, though their voxel model calculation of support volume might be hard to implement in the time I have for this project.
#figure(
  image("smallest_torroid.png", width: 50%),
  caption: [possible aplication of smallest annulus. Images from Resource 1.],
  placement: bottom
)
== Resource 2
Majhi, Jayanth, et al. “On some geometric optimization problems in layered manufacturing.” Computational Geometry, vol. 12, no. 3–4, Apr. 1999, pp. 219–239, https://doi.org/10.1016/s0925-7721(99)00002-4. 

This paper introduced an alternative method of support volume calculation. It generated a quadtree of the points below the bounding box of a face, with a height bound when the smallest box is 0.01% of the root area. Then, for each box overlapping the upper face, it calculated the support volume as a rectangular prism with a base the size of the quadtree box, and a height defined as the difference in the average height of the points on the upper face that lie within the box, and the average height of the points on the lower face(s) that lie within the box. This would be a faster calculation than the voxel model approximation, but I believe it would also be less accurate. This quadtree method would also be easier for me to implement, as CGAL already has a quadtree structure I can use.

== Resource 3
Cha Zhang, and Tsuhan Chen. “Efficient feature extraction for 2D/3D objects in mesh representation.” Proceedings 2001 International Conference on Image Processing (Cat. No.01CH37205), vol. 2, pp. 935–938, https://doi.org/10.1109/icip.2001.958278. 

This paper has various nuts-and-bolts ways of measuring the volume and centroid of a 3D mesh, which I believe will be helpful in determining the support volume.

= Notes
The original file was too large for the submitty gradable, so I had to compress it twice (this is why the image quality is so low)