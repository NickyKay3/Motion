# MOTION

Generate movement. Not automation.

`MOTION` is a JUCE-based movement generator under `COOLKALMCOLLECTIVE`, designed as the partner plugin to AXIS.

## Structure

- `Source/MotionParameters.h`: stable parameter IDs, enums, text formatting, and version-ready parameter layout.
- `Source/MotionEngine.*`: the behavior-based motion generator. Version 1 is active now; Version 2 and 3 hooks are scaffolded here.
- `Source/UI/MotionStyle.h`: reusable brand colors, spacing, typography helpers, and panel drawing utilities shared across the product line.
- `Source/UI/MotionControls.*`: custom knobs, choice buttons, stat panels, and the animated movement display.
- `Source/PluginProcessor.*`: gain processing, host sync handling, smoothing, and editor-facing telemetry.
- `Source/PluginEditor.*`: MOTION layout, control wiring, and family branding placement.

## Quick Customization

- Change brand colors and surface treatment in `Source/UI/MotionStyle.h`.
- Change branding text placement in `Source/PluginEditor.cpp`.
- Change layout proportions in `Source/PluginEditor.cpp::resized`.
- Extend DSP behavior in `Source/MotionEngine.cpp`.
- Promote Version 2 and 3 controls in the UI by attaching the already-defined parameters from `Source/MotionParameters.h`.
