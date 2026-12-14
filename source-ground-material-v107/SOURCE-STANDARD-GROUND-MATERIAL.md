# Restore the native default ground surface

The generated top-level attempted to assign the standard-ground symbol
from the stock Stone symbol before initializing Stone. The ordinary
native PAT handler therefore selected a null material for normal terrain.
The active surface multiplied running speed by zero even though native
Circle Pad motion, buttons, and collision flags were correct.

After top-level initialization, restore the original authored alias only
when its slot is still unbound and the Stone value is the typed original
surface with the authored unity target-speed scale. The game's usual
material branches, steering, collision geometry, and speeds are not
replaced or tuned. The host test refuses missing, malformed, or already
defined substitutions.

Exact same-input Azahar Sandover runs: both Circle Pad axes reached the
game before and after. The former source showed a zero effective running
speed and zero desired movement; the fixed source showed the authored
10 m/s full-scale parameter, nonzero directional thrust, and actor
movement. This does not guarantee an unassisted route to Sentinel Beach
or a physical console result.
