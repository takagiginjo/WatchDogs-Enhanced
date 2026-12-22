# Watch Dogs Enhanced Unified 0.1 EXP

Based on the supplied Gabarsolon Watch Dogs DLSS 1.2.4.0 source (MIT, see LICENSE).
This is not the unofficial 1.2.4.5 Disrupt compatibility build. Different game
builds may not expose the render scale setting. Do not discard the known-good DLL.

Back up bin/wddlss.addon64 and disable the separate WatchDogs-Enhanced addon.
Replace only wddlss.addon64. Keep the working NVIDIA runtime and ReShade with
full addon support. Play offline and use Temporal SMAA. Test DLSS Quality
with effects disabled first, then enable pre-HUD effects in the addon overlay.
Native DLAA uses the late path with Windy City II; stock early DLAA and HDR
are deliberately left untouched. Turn native motion blur off if available.
This candidate does not change engine compatibility offsets or NGX history.

The experimental vector blur uses decoded native velocities in render pixels,
scaled into output pixels, with depth and velocity rejection; 8/16 taps.
Soft defocus is a separate radial two-ring bilinear filter; CA, soft bloom,
exposure, contrast and saturation have independent controls. Settings persist
in the WDUnified section. The master switch starts off. Optional effects
shader failure leaves the original DLSS result intact; counters in the overlay
and wddlss.log identify pre-HUD executions. Do not use this with other DLSS
addons. Game behavior and performance require actual testing.
