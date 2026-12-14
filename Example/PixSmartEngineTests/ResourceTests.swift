import XCTest
import PixSmartEngine

final class ResourceTests: XCTestCase {
    func testLicensesAndModelsAreInTheResourceBundle() {
        XCTAssertEqual(PixSmartLicenseAuth.missingResourceFileNames() ?? [], [])
    }
}
