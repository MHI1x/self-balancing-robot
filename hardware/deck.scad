// Draft deck, sizes in mm. Check against your real parts.
width = 90;
depth = 60;
thick = 4;
inset = 6;     // rod hole distance from edges
hole  = 3.4;   // M3 clearance

difference() {
  cube([width, depth, thick]);
  for (x = [inset, width - inset], y = [inset, depth - inset])
    translate([x, y, -1]) cylinder(d = hole, h = thick + 2, $fn = 30);
  // slots for cables or cable ties
  for (x = [width * 0.25, width * 0.75 - 4])
    translate([x, depth / 2 - 10, -1]) cube([4, 20, thick + 2]);
}
