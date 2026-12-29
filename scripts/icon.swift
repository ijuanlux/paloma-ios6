// Paloma's own icon: a folded-paper dove on a dusk gradient. swift scripts/icon.swift out.png
import AppKit
let n = 1024.0, r = NSBitmapImageRep(bitmapDataPlanes: nil, pixelsWide: 1024, pixelsHigh: 1024, bitsPerSample: 8, samplesPerPixel: 4, hasAlpha: true, isPlanar: false, colorSpaceName: .deviceRGB, bytesPerRow: 0, bitsPerPixel: 0)!
NSGraphicsContext.current = NSGraphicsContext(bitmapImageRep: r)
NSGradient(starting: NSColor(red: 0.36, green: 0.35, blue: 0.93, alpha: 1), ending: NSColor(red: 0.98, green: 0.52, blue: 0.47, alpha: 1))!.draw(in: NSRect(x: 0, y: 0, width: n, height: n), angle: -60)
func t(_ g: Double, _ p: [(Double, Double)]) { let b = NSBezierPath(); b.move(to: NSPoint(x: p[0].0, y: p[0].1)); for q in p.dropFirst() { b.line(to: NSPoint(x: q.0, y: q.1)) }; b.close(); b.lineJoinStyle = .round; NSColor(calibratedWhite: g, alpha: 1).set(); b.fill(); b.lineWidth = 6; b.stroke() }
t(0.80, [(520, 470), (640, 880), (400, 600)])            // far wing
t(0.93, [(150, 250), (330, 520), (560, 330)])            // tail
t(1.00, [(330, 520), (760, 560), (560, 300)])            // body
t(0.97, [(420, 530), (300, 860), (700, 555)])            // near wing
t(0.88, [(560, 300), (760, 560), (800, 640), (690, 420)]) // breast
t(1.00, [(740, 550), (800, 680), (850, 610)])            // head
t(0.35, [(838, 640), (905, 600), (850, 605)])            // beak
try! r.representation(using: .png, properties: [:])!.write(to: URL(fileURLWithPath: CommandLine.arguments[1]))
