#pragma once

#include "core/Compat.h"
#include "core/Offline.h"
#include "game/Forward.h"

namespace mm
{
// The informal protocol WebRequest calls back. The original asks respondsToSelector: first, so a delegate
// that doesn't override a method just doesn't hear about it.
class WebRequestDelegate
{
public:
    virtual ~WebRequestDelegate() = default;
    virtual void requestFinishedWithData(WebRequest* request, const std::string& data) {}
    virtual void requestFailedWithError(WebRequest* request, offline::Error* error) {}
};

// An NSURLConnection wrapper that collects the response and hands it to its delegate. In the port the
// connection never reaches the network: once started it fails like NSURLConnection with no connection.
class WebRequest : public ax::Object
{
public:
    WebRequest() = default;
    ~WebRequest() override;

    bool initWithURL(const std::string& url);                   // -[WebRequest initWithURL:]
    void start();                                               // -[WebRequest start]
    void cancel();                                              // -[WebRequest cancel]
    void connectionDidReceiveData(const std::string& data);     // -[WebRequest connection:didReceiveData:]
    void connectionDidFinishLoading();                          // -[WebRequest connectionDidFinishLoading:]
    void connectionDidFailWithError(offline::Error* error);     // -[WebRequest connection:didFailWithError:]
    WebRequestDelegate* delegate() const { return _delegate; }  // PORT: -[WebRequest delegate] (generated)
    void setDelegate(WebRequestDelegate* v) { _delegate = v; }  // PORT: -[WebRequest setDelegate:] (generated)
    const std::string& downloadedData() const { return _downloadedData; }  // PORT: -[WebRequest downloadedData]
    void setDownloadedData(const std::string& v) { _downloadedData = v; }  // PORT: -[WebRequest setDownloadedData:]
    ax::ValueMap& userData() { return _userData; }                         // PORT: -[WebRequest userData] (generated)
    const ax::ValueMap& userData() const { return _userData; }
    void setUserData(const ax::ValueMap& v) { _userData = v; }  // PORT: -[WebRequest setUserData:] (generated)
    const std::string& url() const { return _url; }

    // [[WebRequest alloc] initWithURL:] followed by autorelease.
    static WebRequest* create(const std::string& url);

protected:
    WebRequestDelegate* _delegate{nullptr};  // 0x4
    std::string _downloadedData{};           // 0x8
    // 0xc: the NSURLConnection, created stopped (startImmediately:NO). The port keeps its URL and state.
    std::string _url{};
    bool _started{};
    bool _cancelled{};
    ax::ValueMap _userData{};  // 0x10
};
// stringByAddingPercentEscapesUsingEncoding:NSASCIIStringEncoding, which the game applies to every
// request URL. A string that is not ASCII gives nil (an empty string).
std::string addingPercentEscapes(const std::string& s);
}  // namespace mm
