# ClipboardApp2

A small Windows C++/WinRT learning project that enumerates clipboard formats and reads clipboard text. It explores asynchronous WinRT operations and keeping a single-threaded apartment responsive with a Windows message pump.

Open `ClipboardApp2.sln` in Visual Studio with the C++ desktop tools and Windows SDK installed, restore the project's NuGet dependencies, and build the solution. A fresh Windows build has not yet been validated by CI.

For a local demonstration, copy a harmless synthetic string such as `clipboard-demo` before running the program. The program prints clipboard data to the console; do not demonstrate it with passwords, tokens, private messages, or customer information on the clipboard.

This is a learning sample, not a background clipboard service or a supported product. No project-wide license has been selected for the original code; dependencies retain their own terms.
