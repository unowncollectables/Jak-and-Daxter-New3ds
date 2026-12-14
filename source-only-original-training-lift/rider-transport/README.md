# Repair original Geyser Rock lift rider coordinates

The integrated support leaf allowed the original detector to acquire exactly one rider and wake the lift on landing. A read-only guest observation showed two bad generated fields after detection: the rider handle retained the correct process cell but had PID zero, and its joint-local vector had enormous XYZ values and a homogeneous W greater than 500. The original pull callback could not carry the rider.

The narrow repair leaves contact selection and the event on the original stock detector. For this specific original lift, contact primitive, and actual active player handle only, normalize the handle to its live process PID and recover the local vector by solving the affine transform using the original joint before it moves. The existing original spline, animation and rider-pull callback retain ownership. No stage change, synthetic collision, stored progress changes, private asset or prepositioning code here.

Host UBSan tests verify vertical support and edge filtering, scaled and rotated affine inversion at large coordinates, singular and nonfinite rejection. The combined ARM compile passed, and the revised candidate cold-loaded the genuine File 2 before isolated rider testing.
