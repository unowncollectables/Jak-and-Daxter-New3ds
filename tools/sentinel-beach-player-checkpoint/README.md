# Live original Jak and Daxter in the Beach preview

A cold Load Game into Sentinel Beach could walk on the original geometry
but did not draw Jak. The Village renderer borrowed an already initialized
player context from Training; this isolated cold Beach route had none.
Only in the exact standalone Beach terrain context and current native Beach
name, the small adapter runs the existing MERC binder once. Ordinary
Training initialization and unselected contexts keep the stock control flow.

Native Azahar: original Jak (3,328 vertices) and Daxter on the original
shoulder bone were visible above the verified terrain. Stand, walk and jump
changed to original clips on real inputs. The native audio queue recorded
sand footsteps and jump; the camera continues to be a preview. No new save
or game asset is included. The isolated preview is not a coherent port
build, a full Beach clear, or proof on physical New 3DS.

- Create the private prior probe from the Sentinel Beach entry checkpoint.
- Run `make_beach_player_preview.py CAMERA_CXI OUT_CXI` with devkitARM.
- Run the prior native cold Boot/Load Game harness and use
  `check_beach_player.py RUN` for original model/clip/motion/queue evidence.
- Still open: pickups, additional areas, and a dedicated stage context
  before integrating the preview into a test build.
