# Rust/wgpu shop GUI

The Visual Studio project builds this Rust `cdylib`, links its generated import
library, and copies the DLL beside the C++ executable. The C++ entry point calls
the exported `shop_gui_run` function.

The GUI uses eframe's wgpu renderer. From a Visual Studio Developer Command
Prompt, install the matching Rust target (`x86_64-pc-windows-msvc` for x64 or
`i686-pc-windows-msvc` for Win32), then build `Shop_2.slnx`. Cargo downloads
the Rust dependencies on the first build.

On startup, choose the standard inventory or an empty custom inventory. The
GUI provides sign-in, checkout, stock and price management, employee accounts,
roles, fines, and income reports.

## Download a ready-to-run Windows build

Push a version tag such as `v1.0.0` to start the Windows release workflow. It
publishes `Shop-windows-x64-v1.0.0.zip` to GitHub Releases. Extract the ZIP and
run `Shop_2.exe`; keep `shop_gui.dll` beside it. The package includes a copy of
this README as `README.txt`.

The sample accounts are `Admin` / `Admin`, `User 1` / `User 1`, and `User 2` /
`User 2`. Data remains in memory and resets when the application closes, as it
did in the original console application.
