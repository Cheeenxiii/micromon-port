#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class WebRequest : public ax::Object
{
public:
    WebRequest()           = default;
    ~WebRequest() override = default;

    bool initWithURL(ax::Object* url0);  // -[WebRequest initWithURL:]
    void start();                        // -[WebRequest start]
    void cancel();                       // -[WebRequest cancel]
    void connectionDidReceiveData(ax::Object* connection0,
                                  const ax::ValueMap& data1);  // -[WebRequest connection:didReceiveData:]
    void connectionDidFinishLoading(ax::Object* loading0);     // -[WebRequest connectionDidFinishLoading:]
    void connectionDidFailWithError(ax::Object* connection0,
                                    ax::Object* error1);  // -[WebRequest connection:didFailWithError:]
    ax::Object* delegate() const { return _delegate; }    // PORT: -[WebRequest delegate] (generated)
    void setDelegate(ax::Object* v) { _delegate = v; }    // PORT: -[WebRequest setDelegate:] (generated)
    void* /*NSMutableData*/ downloadedData() const
    {
        return _downloadedData;
    }  // PORT: -[WebRequest downloadedData] (generated)
    void setDownloadedData(void* /*NSMutableData*/ v)
    {
        _downloadedData = v;
    }                                                         // PORT: -[WebRequest setDownloadedData:] (generated)
    void* /*NSURLConnection*/ conn() const { return _conn; }  // PORT: -[WebRequest conn] (generated)
    void setConn(void* /*NSURLConnection*/ v) { _conn = v; }  // PORT: -[WebRequest setConn:] (generated)
    ax::ValueMap& userData() { return _userData; }            // PORT: -[WebRequest userData] (generated)
    const ax::ValueMap& userData() const { return _userData; }
    void setUserData(const ax::ValueMap& v) { _userData = v; }  // PORT: -[WebRequest setUserData:] (generated)

protected:
    ax::Object* _delegate{nullptr};             // 0x4
    void* /*NSMutableData*/ _downloadedData{};  // 0x8
    void* /*NSURLConnection*/ _conn{};          // 0xc
    ax::ValueMap _userData{};                   // 0x10
};
}  // namespace mm
