// pch.h
#pragma once

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>       // Add this for IAsyncOperation<T> and AsyncStatus
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.ApplicationModel.DataTransfer.h>
#include <winrt/Windows.Storage.Streams.h>
#include <iostream>
#include <windows.h>  // For GetConsoleWindow, SetForegroundWindow, PeekMessage, etc.
#include <wil/resource.h>  // For wil::scope_exit

