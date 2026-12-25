// swift-tools-version: 5.9
// The swift-tools-version declares the minimum version of Swift required to build this package.

import Foundation
import PackageDescription

// 1. Published / setup.sh mode: spine-c and spine-cpp are copied locally into
//    Sources/spine_flutter/.
// 2. Git / path monorepo mode: reuse the official SpineC product from the
//    already-checked-out spine-runtimes root Package.swift (either directly 3
//    levels up, or located via the host Flutter app's .dart_tool/package_config.json
//    after Flutter 3.50+ copies spine-flutter/ into build/.../SourcePackages/).
// 3. Standalone fallback: fetch SpineC from EsotericSoftware/spine-runtimes.
let fileManager = FileManager.default
let packageDir = URL(fileURLWithPath: #filePath).deletingLastPathComponent()

let hasLocalSources = fileManager.fileExists(
    atPath: packageDir
        .appendingPathComponent("Sources/spine_flutter/spine-c/src/extensions.cpp")
        .path
)

func isValidSpineRepoRoot(_ dir: URL) -> Bool {
    fileManager.fileExists(atPath: dir.appendingPathComponent("Package.swift").path)
        && fileManager.fileExists(
            atPath: dir.appendingPathComponent("spine-ios/Sources/SpineC/src/extensions.cpp").path
        )
}

func findLocalSpineRepoRoot(from packageDir: URL) -> URL? {
    // Direct monorepo layout: <repo>/spine-flutter/{ios,macos}/spine_flutter
    let directRoot = packageDir
        .deletingLastPathComponent()
        .deletingLastPathComponent()
        .deletingLastPathComponent()
    if isValidSpineRepoRoot(directRoot) {
        return directRoot
    }

    // Copied by Flutter 3.50+ into <app>/build/{ios,macos}/SourcePackages/spine-flutter/...
    var cursor = packageDir
    for _ in 0..<10 {
        let dartToolDir = cursor.appendingPathComponent(".dart_tool", isDirectory: true)
        let configURL = dartToolDir.appendingPathComponent("package_config.json")
        if fileManager.fileExists(atPath: configURL.path),
           let data = try? Data(contentsOf: configURL),
           let json = try? JSONSerialization.jsonObject(with: data) as? [String: Any],
           let packages = json["packages"] as? [[String: Any]],
           let entry = packages.first(where: { ($0["name"] as? String) == "spine_flutter" }),
           let rootUri = entry["rootUri"] as? String
        {
            let pluginDir: URL?
            if rootUri.hasPrefix("file://") {
                pluginDir = URL(string: rootUri)?.standardizedFileURL
            } else {
                pluginDir = URL(fileURLWithPath: rootUri, relativeTo: dartToolDir).standardizedFileURL
            }
            if let repoRoot = pluginDir?.deletingLastPathComponent(),
               isValidSpineRepoRoot(repoRoot)
            {
                return repoRoot
            }
        }
        let parent = cursor.deletingLastPathComponent()
        if parent.path == cursor.path {
            break
        }
        cursor = parent
    }
    return nil
}

let localRepoRoot: URL? = hasLocalSources ? nil : findLocalSpineRepoRoot(from: packageDir)
let spinePackageIdentity: String = localRepoRoot?.lastPathComponent.lowercased() ?? "spine-runtimes"

let packageDependencies: [Package.Dependency]
if hasLocalSources {
    packageDependencies = []
} else if let localRepoRoot {
    packageDependencies = [.package(path: localRepoRoot.path)]
} else {
    packageDependencies = [
        .package(
            url: "https://github.com/EsotericSoftware/spine-runtimes.git",
            revision: "ee2a10936a103ac187d74f7709f855653e923eae"
        )
    ]
}

let package = Package(
    name: "spine_flutter",
    platforms: [
        .macOS("10.15")
    ],
    products: [
        // Dynamic, so the Dart side can load it via
        // DynamicLibrary.open('spine-flutter.framework/spine-flutter').
        .library(name: "spine-flutter", type: .dynamic, targets: ["spine_flutter"])
    ],
    dependencies: packageDependencies,
    targets: [
        .target(
            name: "spine_flutter",
            dependencies: hasLocalSources
                ? []
                : [
                    .product(name: "SpineC", package: spinePackageIdentity)
                ],
            exclude: hasLocalSources
                ? ["spine-c/include/module.modulemap"]
                : [],
            publicHeadersPath: "include",
            cxxSettings: hasLocalSources
                ? [
                    .headerSearchPath("spine-cpp/include"),
                    .headerSearchPath("spine-c/include"),
                    .headerSearchPath("spine-c/src"),
                    .headerSearchPath("spine-c/src/generated"),
                ]
                : [],
            linkerSettings: hasLocalSources
                ? []
                : [
                    .linkedLibrary("c++"),
                    .unsafeFlags(["-Wl,-all_load"]),
                ]
        )
    ],
    cxxLanguageStandard: .cxx11
)
