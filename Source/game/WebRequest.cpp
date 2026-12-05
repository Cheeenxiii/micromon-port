#include "game/WebRequest.h"

using namespace ax;

namespace mm
{
// PORT: -[WebRequest initWithURL:]  @ 0x000e2fa4
bool WebRequest::initWithURL(const std::string& url)
{
    // NSURLRequest requestWithURL:cachePolicy:NSURLRequestReloadIgnoringLocalCacheData timeoutInterval:0
    setUserData(ValueMap{});
    setDownloadedData("");
    _url = url;
    return true;
}

WebRequest* WebRequest::create(const std::string& url)
{
    auto* request = new WebRequest();
    request->initWithURL(url);
    request->autorelease();
    return request;
}

// PORT: -[WebRequest start]  @ 0x000e30cc
void WebRequest::start()
{
    if (_started)
        return;
    _started = true;
    // The connection holds on to its delegate (this request) until it ends, then reports that the
    // device is offline. NSURLConnection never calls back on a cancelled connection.
    retain();
    offline::later([this] {
        if (!_cancelled)
            connectionDidFailWithError(offline::urlError());
        release();
    });
}

// PORT: -[WebRequest cancel]  @ 0x000e30f4
void WebRequest::cancel()
{
    _cancelled = true;
}

// PORT: -[WebRequest connection:didReceiveData:]  @ 0x000e311c
void WebRequest::connectionDidReceiveData(const std::string& data)
{
    _downloadedData += data;
}

// PORT: -[WebRequest connectionDidFinishLoading:]  @ 0x000e3148
void WebRequest::connectionDidFinishLoading()
{
    if (delegate())
        delegate()->requestFinishedWithData(this, _downloadedData);
}

// PORT: -[WebRequest connection:didFailWithError:]  @ 0x000e31ac
void WebRequest::connectionDidFailWithError(offline::Error* error)
{
    if (delegate())
        delegate()->requestFailedWithError(this, error);
}

// PORT: -[WebRequest dealloc]  @ 0x000e3210
WebRequest::~WebRequest()
{
    setDelegate(nullptr);
}

// Escapes the characters that are not legal in a URL and keeps the reserved ones.
std::string addingPercentEscapes(const std::string& s)
{
    static const char hex[] = "0123456789ABCDEF";
    std::string out;
    for (unsigned char c : s)
    {
        if (c >= 0x80)
            return {};
        if (c <= 0x20 || c == 0x7f || std::string_view("\"%<>[\\]^`{|}").find(char(c)) != std::string_view::npos)
        {
            out += '%';
            out += hex[c >> 4];
            out += hex[c & 0xf];
        }
        else
            out += char(c);
    }
    return out;
}

}  // namespace mm
