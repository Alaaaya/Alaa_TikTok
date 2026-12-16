import XCTest
final class Reference69Gestures: XCTestCase {
    func testNativeGestureDeliveryDuringRelayout() {
        let app = XCUIApplication()
        app.launchArguments = ["--ui-gestures"]
        app.launch()
        let result = app.staticTexts["native-result"]
        let comment = app.buttons["Comment"]
        XCTAssertTrue(comment.waitForExistence(timeout: 15))
        comment.tap()
        XCTAssertTrue(result.waitForExistence(timeout: 5))
        XCTAssertEqual(result.label, "comment=1")
        app.buttons["Music"].tap()
        XCTAssertEqual(result.label, "music=1")
        app.buttons["Like"].tap()
        XCTAssertEqual(result.label, "like=1")
        app.buttons["Repost in share sheet"].tap()
        XCTAssertEqual(result.label, "share=1")
        app.buttons["Send"].tap()
        XCTAssertEqual(result.label, "share=2")
        app.buttons["More"].tap()
        app.buttons["Save"].tap()
        XCTAssertEqual(result.label, "save=1")
        app.buttons["Home"].tap()
        XCTAssertEqual(result.label, "home=1")
        app.buttons["For You"].tap()
        XCTAssertEqual(result.label, "home=2")
        // A long touch overlaps dozens of production scan/native-layout passes.
        app.buttons["Like"].press(forDuration: 0.7)
        XCTAssertEqual(result.label, "like=2")
        let like = app.buttons["Like"]
        let start = like.coordinate(withNormalizedOffset: CGVector(dx: 0.5, dy: 0.25))
        let away = start.withOffset(CGVector(dx: -150, dy: 0))
        start.press(forDuration: 0.15, thenDragTo: away)
        XCTAssertEqual(result.label, "like=2", "drag outside must cancel native control activation")
        let shot = XCTAttachment(screenshot: app.screenshot())
        shot.name = "reference69-gesture-delivery"
        shot.lifetime = .keepAlways
        add(shot)
    }
}
