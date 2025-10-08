// main.cpp
#include "pch.h"

using namespace winrt;
using namespace winrt::Windows::ApplicationModel::DataTransfer;
using namespace winrt::Windows::Storage::Streams;
using namespace winrt::Windows::Foundation;  // For AsyncStatus and IAsyncOperation

// Simple message pump to keep STA responsive
void PumpMessages()
{
    MSG msg = {};
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}

// Helper to wait for an IAsyncOperation<T> with message pumping (STA-safe)
template <typename T>
T WaitForAsyncOperation(IAsyncOperation<T> const& asyncOp)
{
    HANDLE completionEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!completionEvent)
    {
        throw hresult_error(HRESULT_FROM_WIN32(GetLastError()));
    }

    auto closer = wil::scope_exit([&] { CloseHandle(completionEvent); });  // RAII close (requires <wil/resource.h> if available; otherwise manual)

    T result;
    bool completed = false;
    asyncOp.Completed([completionEvent, &result, &completed](IAsyncOperation<T> const& op, AsyncStatus status) mutable
        {
            if (status == AsyncStatus::Completed)
            {
                result = op.GetResults();
            }
            else if (status == AsyncStatus::Error)
            {
                throw hresult_error(op.ErrorCode());
            }
            // Signal completion (success or error)
            completed = true;
            SetEvent(completionEvent);
        });

    // Wait with message pumping
    HANDLE objects[] = { completionEvent };
    for (;;)
    {
        DWORD waitResult = MsgWaitForMultipleObjects(static_cast<DWORD>(std::size(objects)), objects, FALSE, INFINITE, QS_ALLINPUT);
        if (waitResult == WAIT_OBJECT_0)  // Completion event signaled
        {
            break;
        }
        else if (waitResult == WAIT_OBJECT_0 + static_cast<DWORD>(std::size(objects)))  // Messages pending
        {
            MSG msg = {};
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
            {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }
        else
        {
            // Wait failed (e.g., abandoned)
            throw hresult_error(HRESULT_FROM_WIN32(GetLastError()));
        }
    }

    if (!completed)
    {
        asyncOp.Cancel();
        throw hresult_error(E_FAIL, L"Async operation did not complete.");
    }

    return result;
}

int main()
{
    // Initialize WinRT apartment in STA mode (required for clipboard)
    init_apartment(apartment_type::single_threaded);

    // Force console to foreground and focus (required for clipboard access)
    HWND consoleWindow = GetConsoleWindow();
    if (consoleWindow)
    {
        SetForegroundWindow(consoleWindow);
        SetFocus(consoleWindow);
    }

    // Pump any pending messages to ensure STA is ready
    PumpMessages();

    try
    {
        // Get the current clipboard content
        DataPackageView content = Clipboard::GetContent();

        // Check if text is available
        if (content.AvailableFormats().Size() > 0)
        {
            std::wcout << L"Clipboard content formats:" << std::endl;
            for (auto const& format : content.AvailableFormats())
            {
                std::wcout << L" - " << format.c_str() << std::endl;
                PumpMessages();  // Pump after each format to prevent blocks during enumeration
            }

            // If text is available, retrieve and print it (with pumping wait)
            if (content.Contains(StandardDataFormats::Text()))
            {
                hstring text = WaitForAsyncOperation(content.GetTextAsync());
                std::wcout << L"\nClipboard text: " << text.c_str() << std::endl;
            }
            else
            {
                std::wcout << L"\nNo text in clipboard." << std::endl;
            }
        }
        else
        {
            std::wcout << L"Clipboard is empty." << std::endl;
        }
    }
    catch (hresult_error const& ex)
    {
        std::wcout << L"Error accessing clipboard: " << ex.message().c_str() << std::endl;
    }

    return 0;
}