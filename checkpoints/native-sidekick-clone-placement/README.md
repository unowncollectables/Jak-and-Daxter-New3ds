# Use Daxter's original sidekick-clone placement

Apply this source patch after the coherent gameplay pose checkpoint.
The prior draw fix consumes original remapped sidekick channels with
proper joint scale compensation. It removes some visible stretching
in live Azahar, but a few ground-pound frames still inherit too much
of the old approximate shoulder transform.

The original sidekick-clone state's typed cspace callback places the
rider with its own unit quaternion at the original parent's cspace
position. Use that original callback's validated parameters for the
render-only placement. The actual sidekick remains owned by Jak. If
the callback or its parameters do not match the supported stock path,
keep the earlier relative rig placement. This neither changes collision
nor edits the original sidekick joint controller.

ARM compilation passed. The exact cold-boot replay is checking visual
admission and normal ground-pound action; a handheld check has not
been run. This is source only.
