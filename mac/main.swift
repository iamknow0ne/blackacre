import Cocoa
import WebKit
import UniformTypeIdentifiers
// Serves the bundled game over a private scheme so modules, fetch and saves work offline
final class Files: NSObject, WKURLSchemeHandler {
    let root = Bundle.main.resourceURL!.appendingPathComponent("game")
    let types = ["html": "text/html", "js": "text/javascript", "json": "application/json", "png": "image/png", "m4a": "audio/mp4", "mp3": "audio/mpeg", "woff2": "font/woff2"]
    func webView(_ w: WKWebView, start t: WKURLSchemeTask) {
        let p = t.request.url!.path; let f = root.appendingPathComponent(p == "/" ? "index.html" : p).standardizedFileURL
        guard f.path.hasPrefix(root.standardizedFileURL.path), let d = try? Data(contentsOf: f) else {
            t.didReceive(HTTPURLResponse(url: t.request.url!, statusCode: 404, httpVersion: nil, headerFields: nil)!); t.didFinish(); return }
        t.didReceive(HTTPURLResponse(url: t.request.url!, statusCode: 200, httpVersion: "HTTP/1.1", headerFields: ["Content-Type": types[f.pathExtension] ?? "application/octet-stream", "Content-Length": "\(d.count)"])!)
        t.didReceive(d); t.didFinish()
    }
    func webView(_ w: WKWebView, stop t: WKURLSchemeTask) {}
}
final class App: NSObject, NSApplicationDelegate {
    var win: NSWindow!; var web: WKWebView!; let files = Files()
    func applicationDidFinishLaunching(_ n: Notification) {
        let c = WKWebViewConfiguration(); c.setURLSchemeHandler(files, forURLScheme: "blackacre"); c.mediaTypesRequiringUserActionForPlayback = []; if #available(macOS 12.3, *) { c.preferences.isElementFullscreenEnabled = true }
        web = WKWebView(frame: .zero, configuration: c); web.setValue(false, forKey: "drawsBackground")
        win = NSWindow(contentRect: NSRect(x: 0, y: 0, width: 1280, height: 720), styleMask: [.titled, .closable, .miniaturizable, .resizable], backing: .buffered, defer: false)
        win.title = "Black Acre"; win.backgroundColor = .black; win.contentView = web; win.collectionBehavior = [.fullScreenPrimary]; win.minSize = NSSize(width: 640, height: 400); win.center(); win.makeKeyAndOrderFront(nil); win.makeFirstResponder(web)
        let m = NSMenu(), a = NSMenuItem(), s = NSMenu(); s.addItem(withTitle: "Full Screen", action: #selector(NSWindow.toggleFullScreen(_:)), keyEquivalent: "f"); s.addItem(withTitle: "Quit Black Acre", action: #selector(NSApplication.terminate(_:)), keyEquivalent: "q"); a.submenu = s; m.addItem(a); NSApp.mainMenu = m
        web.load(URLRequest(url: URL(string: "blackacre://game/index.html")!)); NSApp.activate(ignoringOtherApps: true)
        if let out = ProcessInfo.processInfo.environment["BA_SNAPSHOT"] { DispatchQueue.main.asyncAfter(deadline: .now() + 6) { self.web.takeSnapshot(with: nil) { img, _ in if let t = img?.tiffRepresentation, let b = NSBitmapImageRep(data: t) { try? b.representation(using: .png, properties: [:])?.write(to: URL(fileURLWithPath: out)) }; NSApp.terminate(nil) } } }
    }
    func applicationShouldTerminateAfterLastWindowClosed(_ s: NSApplication) -> Bool { true }
}
let app = NSApplication.shared; let d = App(); app.delegate = d; app.setActivationPolicy(.regular); app.run()
