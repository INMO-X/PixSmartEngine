import UIKit
import PixSmartEngine

final class ViewController: UIViewController {
    private let label = UILabel()

    override func viewDidLoad() {
        super.viewDidLoad()
        title = "PixSmartEngine"
        view.backgroundColor = .systemBackground
        let missing = PixSmartLicenseAuth.missingResourceFileNames() ?? []
        label.numberOfLines = 0
        label.text = missing.isEmpty
            ? "PixSmartEngine.bundle 里的授权和模型文件齐全"
            : "缺少：\(missing.joined(separator: ", "))"
        label.translatesAutoresizingMaskIntoConstraints = false
        view.addSubview(label)
        NSLayoutConstraint.activate([
            label.topAnchor.constraint(equalTo: view.safeAreaLayoutGuide.topAnchor, constant: 24),
            label.leadingAnchor.constraint(equalTo: view.layoutMarginsGuide.leadingAnchor),
            label.trailingAnchor.constraint(equalTo: view.layoutMarginsGuide.trailingAnchor)
        ])
    }
}
