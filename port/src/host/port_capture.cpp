// a picture of the window as a png (--capture-dir), on windows through its capture service and on linux from the x server
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <d3d11.h>
#include <dwmapi.h>
#include <roapi.h>
#include <wincodec.h>
#include <windows.graphics.capture.h>
#include <windows.graphics.capture.interop.h>
#include <windows.graphics.directx.direct3d11.interop.h>
#include <wrl/client.h>
#include <wrl/wrappers/corewrappers.h>
#include <SDL3/SDL_video.h>

#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include <vector>

using Microsoft::WRL::ComPtr;
using Microsoft::WRL::Wrappers::HStringReference;
using namespace ABI::Windows::Graphics;
using namespace ABI::Windows::Graphics::Capture;
using namespace ABI::Windows::Graphics::DirectX;
using namespace ABI::Windows::Graphics::DirectX::Direct3D11;

void fepor_capture_flush();

namespace aurora::gfx {
void synchronize();
}

namespace {

template<typename T>
struct Closeable {
  ComPtr<T> OBJECT;

  ~Closeable() {
    ComPtr<ABI::Windows::Foundation::IClosable> CLOSABLE;
    if (OBJECT && SUCCEEDED(OBJECT.As(&CLOSABLE))) {
      CLOSABLE->Close();
    }
  }
};

bool write_png(const wchar_t *PATH, UINT WIDTH, UINT HEIGHT, UINT STRIDE, BYTE *PIXELS) {
  ComPtr<IWICImagingFactory> FACTORY;
  ComPtr<IWICStream> STREAM;
  ComPtr<IWICBitmapEncoder> ENCODER;
  ComPtr<IWICBitmapFrameEncode> FRAME;
  WICPixelFormatGUID FORMAT = GUID_WICPixelFormat24bppBGR;
  return SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                    IID_PPV_ARGS(&FACTORY))) &&
         SUCCEEDED(FACTORY->CreateStream(&STREAM)) &&
         SUCCEEDED(STREAM->InitializeFromFilename(PATH, GENERIC_WRITE)) &&
         SUCCEEDED(FACTORY->CreateEncoder(GUID_ContainerFormatPng, nullptr, &ENCODER)) &&
         SUCCEEDED(ENCODER->Initialize(STREAM.Get(), WICBitmapEncoderNoCache)) &&
         SUCCEEDED(ENCODER->CreateNewFrame(&FRAME, nullptr)) &&
         SUCCEEDED(FRAME->Initialize(nullptr)) &&
         SUCCEEDED(FRAME->SetSize(WIDTH, HEIGHT)) &&
         SUCCEEDED(FRAME->SetPixelFormat(&FORMAT)) && FORMAT == GUID_WICPixelFormat24bppBGR &&
         SUCCEEDED(FRAME->WritePixels(HEIGHT, STRIDE, STRIDE * HEIGHT, PIXELS)) &&
         SUCCEEDED(FRAME->Commit()) && SUCCEEDED(ENCODER->Commit());
}

// png compression took most of a capture's time, so it runs on a thread of its own. one thread keeps the files in the order
// they were taken, and each appears whole under its name, which the test driver waits for
struct Picture {
  std::wstring PATH;
  UINT WIDTH;
  UINT HEIGHT;
  std::vector<BYTE> BGR;
};

constexpr size_t QUEUE_LIMIT = 4;
std::mutex QUEUE_MUTEX;
std::condition_variable QUEUE_CHANGED;
std::deque<Picture> QUEUE;
std::thread ENCODER_THREAD;
bool QUEUE_CLOSED;

void encode_pictures() {
  const HRESULT COM = RoInitialize(RO_INIT_MULTITHREADED);
  for (;;) {
    Picture NEXT;
    {
      std::unique_lock<std::mutex> LOCK(QUEUE_MUTEX);
      QUEUE_CHANGED.wait(LOCK, [] { return QUEUE_CLOSED || !QUEUE.empty(); });
      if (QUEUE.empty()) break;
      NEXT = std::move(QUEUE.front());
      QUEUE.pop_front();
    }
    QUEUE_CHANGED.notify_all();
    const std::wstring PART = NEXT.PATH + L".part";
    if (!write_png(PART.c_str(), NEXT.WIDTH, NEXT.HEIGHT, NEXT.WIDTH * 3, NEXT.BGR.data()) ||
        !MoveFileExW(PART.c_str(), NEXT.PATH.c_str(), MOVEFILE_REPLACE_EXISTING)) {
      std::fprintf(stderr, "fepor: capture could not be written to %ls\n", NEXT.PATH.c_str());
    }
  }
  if (SUCCEEDED(COM)) RoUninitialize();
}

bool queue_png(const wchar_t *PATH, UINT WIDTH, UINT HEIGHT, std::vector<BYTE> &&BGR) {
  std::unique_lock<std::mutex> LOCK(QUEUE_MUTEX);
  if (!ENCODER_THREAD.joinable()) {
    ENCODER_THREAD = std::thread(encode_pictures);
    // an exit() on the way out still writes the queue
    std::atexit(fepor_capture_flush);
  }
  QUEUE_CHANGED.wait(LOCK, [] { return QUEUE.size() < QUEUE_LIMIT; });
  QUEUE.push_back({PATH, WIDTH, HEIGHT, std::move(BGR)});
  LOCK.unlock();
  QUEUE_CHANGED.notify_all();
  return true;
}

HRESULT capture_print_window(HWND WINDOW, const wchar_t *PATH) {
  // wait for aurora's render worker and dwm before reading back the window so heavy 4k frames are never read stale
  aurora::gfx::synchronize();
  DwmFlush();
  RECT CLIENT;
  if (!GetClientRect(WINDOW, &CLIENT) || CLIENT.right <= 0 || CLIENT.bottom <= 0) {
    return E_FAIL;
  }
  const UINT WIDTH = CLIENT.right;
  const UINT HEIGHT = CLIENT.bottom;
  const UINT STRIDE = WIDTH * 3;
  std::vector<BYTE> BGR(static_cast<size_t>(STRIDE) * HEIGHT);
  HDC DC = CreateCompatibleDC(nullptr);
  if (!DC) {
    return E_FAIL;
  }
  BITMAPINFO INFO{};
  INFO.bmiHeader.biSize = sizeof(INFO.bmiHeader);
  INFO.bmiHeader.biWidth = CLIENT.right;
  INFO.bmiHeader.biHeight = -CLIENT.bottom;
  INFO.bmiHeader.biPlanes = 1;
  INFO.bmiHeader.biBitCount = 32;
  INFO.bmiHeader.biCompression = BI_RGB;
  void *BITS = nullptr;
  HBITMAP BITMAP = CreateDIBSection(DC, &INFO, DIB_RGB_COLORS, &BITS, nullptr, 0);
  HGDIOBJ PREVIOUS = BITMAP ? SelectObject(DC, BITMAP) : nullptr;
  const bool SELECTED = PREVIOUS && PREVIOUS != HGDI_ERROR;
  const bool CAPTURED = SELECTED && PrintWindow(WINDOW, DC, PW_CLIENTONLY | PW_RENDERFULLCONTENT) && GdiFlush();
  if (CAPTURED) {
    const BYTE *BGRA = static_cast<const BYTE *>(BITS);
    for (size_t i = 0; i < static_cast<size_t>(WIDTH) * HEIGHT; ++i) {
      std::memcpy(BGR.data() + i * 3, BGRA + i * 4, 3);
    }
  }
  if (SELECTED) SelectObject(DC, PREVIOUS);
  if (BITMAP) DeleteObject(BITMAP);
  DeleteDC(DC);
  return CAPTURED && queue_png(PATH, WIDTH, HEIGHT, std::move(BGR)) ? S_OK : E_FAIL;
}

HRESULT capture_window(HWND WINDOW, const wchar_t *PATH) {
  ComPtr<IGraphicsCaptureItemInterop> INTEROP;
  ComPtr<IGraphicsCaptureItem> ITEM;
  ComPtr<ID3D11Device> DEVICE;
  ComPtr<ID3D11DeviceContext> CONTEXT;
  ComPtr<IDXGIDevice> DXGI_DEVICE;
  ComPtr<IInspectable> GRAPHICS_DEVICE;
  ComPtr<IDirect3DDevice> FRAME_DEVICE;
  ComPtr<IDirect3D11CaptureFramePoolStatics2> POOL_FACTORY;
  Closeable<IDirect3D11CaptureFramePool> POOL;
  Closeable<IGraphicsCaptureSession> SESSION;
  SizeInt32 SIZE;
  HRESULT HR;

  if (FAILED(HR = RoGetActivationFactory(
      HStringReference(RuntimeClass_Windows_Graphics_Capture_GraphicsCaptureItem).Get(), IID_PPV_ARGS(&INTEROP))) ||
      FAILED(HR = INTEROP->CreateForWindow(WINDOW, IID_PPV_ARGS(&ITEM))) ||
      FAILED(HR = ITEM->get_Size(&SIZE)) ||
      FAILED(HR = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT,
                                   nullptr, 0, D3D11_SDK_VERSION, &DEVICE, nullptr, &CONTEXT)) ||
      FAILED(HR = DEVICE.As(&DXGI_DEVICE)) ||
      FAILED(HR = CreateDirect3D11DeviceFromDXGIDevice(DXGI_DEVICE.Get(), &GRAPHICS_DEVICE)) ||
      FAILED(HR = GRAPHICS_DEVICE.As(&FRAME_DEVICE)) ||
      FAILED(HR = RoGetActivationFactory(
      HStringReference(RuntimeClass_Windows_Graphics_Capture_Direct3D11CaptureFramePool).Get(),
      IID_PPV_ARGS(&POOL_FACTORY))) ||
      FAILED(HR = POOL_FACTORY->CreateFreeThreaded(FRAME_DEVICE.Get(), DirectXPixelFormat_B8G8R8A8UIntNormalized,
                                                  2, SIZE, &POOL.OBJECT)) ||
      FAILED(HR = POOL.OBJECT->CreateCaptureSession(ITEM.Get(), &SESSION.OBJECT))) {
    return HR;
  }
  ComPtr<IGraphicsCaptureSession2> CURSOR;
  if (SUCCEEDED(SESSION.OBJECT.As(&CURSOR))) {
    CURSOR->put_IsCursorCaptureEnabled(false);
  }
  if (FAILED(HR = SESSION.OBJECT->StartCapture())) {
    return HR;
  }

  Closeable<IDirect3D11CaptureFrame> FRAME;
  const ULONGLONG DEADLINE = GetTickCount64() + 750;
  while (!FRAME.OBJECT) {
    if (FAILED(HR = POOL.OBJECT->TryGetNextFrame(&FRAME.OBJECT))) {
      return HR;
    }
    if (FRAME.OBJECT) {
      break;
    }
    if (GetTickCount64() >= DEADLINE) {
      return HRESULT_FROM_WIN32(ERROR_TIMEOUT);
    }
    Sleep(5);
  }

  ComPtr<IDirect3DSurface> SURFACE;
  ComPtr<Windows::Graphics::DirectX::Direct3D11::IDirect3DDxgiInterfaceAccess> ACCESS;
  ComPtr<ID3D11Texture2D> TEXTURE;
  if (FAILED(HR = FRAME.OBJECT->get_ContentSize(&SIZE)) ||
      FAILED(HR = FRAME.OBJECT->get_Surface(&SURFACE)) ||
      FAILED(HR = SURFACE.As(&ACCESS)) ||
      FAILED(HR = ACCESS->GetInterface(IID_PPV_ARGS(&TEXTURE)))) {
    return HR;
  }

  RECT CLIENT;
  RECT BOUNDS;
  POINT ORIGIN{};
  if (!GetClientRect(WINDOW, &CLIENT) || !ClientToScreen(WINDOW, &ORIGIN) ||
      FAILED(HR = DwmGetWindowAttribute(WINDOW, DWMWA_EXTENDED_FRAME_BOUNDS, &BOUNDS, sizeof(BOUNDS)))) {
    return E_FAIL;
  }
  const LONG LEFT = ORIGIN.x - BOUNDS.left;
  const LONG TOP = ORIGIN.y - BOUNDS.top;
  if (LEFT < 0 || TOP < 0 || CLIENT.right <= 0 || CLIENT.bottom <= 0 ||
      LEFT + CLIENT.right > SIZE.Width || TOP + CLIENT.bottom > SIZE.Height) {
    return E_INVALIDARG;
  }

  D3D11_TEXTURE2D_DESC DESC{};
  DESC.Width = CLIENT.right;
  DESC.Height = CLIENT.bottom;
  DESC.MipLevels = 1;
  DESC.ArraySize = 1;
  DESC.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
  DESC.SampleDesc.Count = 1;
  DESC.Usage = D3D11_USAGE_STAGING;
  DESC.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
  ComPtr<ID3D11Texture2D> STAGING;
  if (FAILED(HR = DEVICE->CreateTexture2D(&DESC, nullptr, &STAGING))) {
    return HR;
  }
  const D3D11_BOX BOX{
    static_cast<UINT>(LEFT), static_cast<UINT>(TOP), 0,
    static_cast<UINT>(LEFT + CLIENT.right), static_cast<UINT>(TOP + CLIENT.bottom), 1
  };
  CONTEXT->CopySubresourceRegion(STAGING.Get(), 0, 0, 0, 0, TEXTURE.Get(), 0, &BOX);
  D3D11_MAPPED_SUBRESOURCE MAPPED;
  if (FAILED(HR = CONTEXT->Map(STAGING.Get(), 0, D3D11_MAP_READ, 0, &MAPPED))) {
    return HR;
  }
  const UINT STRIDE = DESC.Width * 3;
  std::vector<BYTE> PIXELS(static_cast<size_t>(STRIDE) * DESC.Height);
  for (UINT y = 0; y < DESC.Height; ++y) {
    const BYTE *SOURCE = static_cast<const BYTE *>(MAPPED.pData) + static_cast<size_t>(y) * MAPPED.RowPitch;
    BYTE *DEST = PIXELS.data() + static_cast<size_t>(y) * STRIDE;
    for (UINT x = 0; x < DESC.Width; ++x) {
      DEST[x * 3] = SOURCE[x * 4];
      DEST[x * 3 + 1] = SOURCE[x * 4 + 1];
      DEST[x * 3 + 2] = SOURCE[x * 4 + 2];
    }
  }
  CONTEXT->Unmap(STAGING.Get(), 0);
  return queue_png(PATH, DESC.Width, DESC.Height, std::move(PIXELS)) ? S_OK : E_FAIL;
}

}

// writes what is still queued and ends the encoder thread
void fepor_capture_flush() {
  {
    std::lock_guard<std::mutex> LOCK(QUEUE_MUTEX);
    QUEUE_CLOSED = true;
  }
  QUEUE_CHANGED.notify_all();
  if (ENCODER_THREAD.joinable()) ENCODER_THREAD.join();
}

bool fepor_capture_png(SDL_Window *WINDOW, const char *PATH) {
  HWND HWND_WINDOW = static_cast<HWND>(SDL_GetPointerProperty(SDL_GetWindowProperties(WINDOW),
                                                             SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr));
  wchar_t WIDE_PATH[4096];
  if (!HWND_WINDOW || !MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, PATH, -1, WIDE_PATH, ARRAYSIZE(WIDE_PATH))) {
    return false;
  }
  const HRESULT COM = RoInitialize(RO_INIT_MULTITHREADED);
  if (FAILED(COM) && COM != RPC_E_CHANGED_MODE) {
    return false;
  }
  const char *BACKEND = std::getenv("FEPOR_CAPTURE_BACKEND");
  const bool PRINT_WINDOW = BACKEND && std::strcmp(BACKEND, "printwindow") == 0;
  const HRESULT RESULT = PRINT_WINDOW ? capture_print_window(HWND_WINDOW, WIDE_PATH) : capture_window(HWND_WINDOW, WIDE_PATH);
  if (SUCCEEDED(COM)) {
    RoUninitialize();
  }
  if (FAILED(RESULT)) {
    std::fprintf(stderr, "fepor: window capture returned 0x%08lx\n", static_cast<unsigned long>(RESULT));
  }
  return SUCCEEDED(RESULT);
}
#else

// the window's own pixels read back from the x server, which holds what aurora presented
// aurora first, xlib's macros (None, Success, Always) break dawn's headers
#include <aurora/gfx.hpp>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <png.h>
#include <SDL3/SDL_video.h>

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {
// xlib's own handler ends the process, which left a half shut down game hanging
int report_x_error(Display *, XErrorEvent *ERROR) {
  std::fprintf(stderr, "fepor: window capture x error %d on request %d\n", ERROR->error_code, ERROR->request_code);
  return 0;
}
}

bool fepor_capture_png(SDL_Window *WINDOW, const char *PATH) {
  if (!WINDOW) {
    return false;
  }
  const SDL_PropertiesID PROPERTIES = SDL_GetWindowProperties(WINDOW);
  Display *DISPLAY_ = static_cast<Display *>(SDL_GetPointerProperty(PROPERTIES, SDL_PROP_WINDOW_X11_DISPLAY_POINTER, nullptr));
  const Window HANDLE_ = static_cast<Window>(SDL_GetNumberProperty(PROPERTIES, SDL_PROP_WINDOW_X11_WINDOW_NUMBER, 0));
  if (!DISPLAY_ || !HANDLE_) {
    return false;
  }
  // the last frame is presented on the render worker, so wait for it
  aurora::gfx::synchronize();
  XSync(DISPLAY_, False);
  XWindowAttributes ATTRIBUTES;
  if (!XGetWindowAttributes(DISPLAY_, HANDLE_, &ATTRIBUTES)) {
    return false;
  }
  const XErrorHandler PREVIOUS = XSetErrorHandler(report_x_error);
  XImage *IMAGE = XGetImage(DISPLAY_, HANDLE_, 0, 0, ATTRIBUTES.width, ATTRIBUTES.height, AllPlanes, ZPixmap);
  XSetErrorHandler(PREVIOUS);
  // xvfb at depth 24 hands out b, g, r, x bytes
  if (!IMAGE || IMAGE->bits_per_pixel != 32 || IMAGE->red_mask != 0xFF0000 || IMAGE->blue_mask != 0xFF) {
    std::fprintf(stderr, "fepor: window capture cannot read the window\n");
    if (IMAGE) XDestroyImage(IMAGE);
    return false;
  }
  std::vector<unsigned char> RGB(static_cast<size_t>(IMAGE->width) * IMAGE->height * 3);
  for (int y = 0; y < IMAGE->height; ++y) {
    const unsigned char *SOURCE = reinterpret_cast<const unsigned char *>(IMAGE->data) + static_cast<size_t>(y) * IMAGE->bytes_per_line;
    unsigned char *DEST = RGB.data() + static_cast<size_t>(y) * IMAGE->width * 3;
    for (int x = 0; x < IMAGE->width; ++x) {
      DEST[x * 3] = SOURCE[x * 4 + 2];
      DEST[x * 3 + 1] = SOURCE[x * 4 + 1];
      DEST[x * 3 + 2] = SOURCE[x * 4];
    }
  }
  png_image PNG{};
  PNG.version = PNG_IMAGE_VERSION;
  PNG.width = IMAGE->width;
  PNG.height = IMAGE->height;
  PNG.format = PNG_FORMAT_RGB;
  // the harness watches for the last capture's file, so it appears whole
  const std::string PART = std::string(PATH) + ".part";
  const bool WRITTEN = png_image_write_to_file(&PNG, PART.c_str(), 0, RGB.data(), 0, nullptr) != 0 &&
                       std::rename(PART.c_str(), PATH) == 0;
  XDestroyImage(IMAGE);
  return WRITTEN;
}
#endif
