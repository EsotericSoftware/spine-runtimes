# spine-libgdx

The spine-libgdx runtime provides functionality to load, manipulate and render [Spine](https://esotericsoftware.com) skeletal animation data using [libgdx](http://www.libgdx.com/).

## Licensing

You are welcome to evaluate the Spine Runtimes and the examples we provide in this repository free of charge.

You can integrate the Spine Runtimes into your software free of charge, but users of your software must have their own [Spine license](https://esotericsoftware.com/spine-purchase). Please make your users aware of this requirement! This option is often chosen by those making development tools, such as an SDK, game toolkit, or software library.

In order to distribute your software containing the Spine Runtimes to others that don't have a Spine license, you need a [Spine license](https://esotericsoftware.com/spine-purchase) at the time of integration. Then you can distribute your software containing the Spine Runtimes however you like, provided others don't modify it or use it to create new software. If others want to do that, they'll need their own Spine license.

For the official legal terms governing the Spine Runtimes, please read the [Spine Runtimes License Agreement](https://esotericsoftware.com/spine-runtimes-license) and Section 2 of the [Spine Editor License Agreement](https://esotericsoftware.com/spine-editor-license#s2).

## Spine version

spine-libgdx works with data exported from Spine 5.0.xx.

spine-libgdx supports all Spine features and is the reference runtime implementation.

libGDX 1.14.3 or later is required. HTML/GWT projects need GWT 2.12 or later.

## Setup

The simplest way to add `spine-libgdx` to your libGDX project is to copy the contents of the `spine-libgdx/src` folder to your project's source folder. However, this is not the recommended approach. Generally, you want to use `spine-libgdx` by depending on it via `Maven` or `Gradle`.

## Maven & Gradle

The spine-libgdx runtime is released to Maven Central through SonaType. We also deploy snapshot builds on every commit to the repository via [GitHub Actions](https://github.com/EsotericSoftware/spine-runtimes/actions).

### Versions

You can find the latest version for release builds [here](https://central.sonatype.com/artifact/com.esotericsoftware.spine/spine-libgdx).

You can find the latest SNAPSHOT version in the SonaType snapshot repository (https://central.sonatype.com/repository/maven-snapshots/com/esotericsoftware/spine/spine-libgdx/).

You can also build and install `spine-libgdx` into your local Maven repository:

```
cd spine-libgdx
./gradlew spine-libgdx:publishToMavenLocal
```

The version number is composed of the corresponding editor `major.minor` version, and runtime update version for the runtime. E.g. `5.0.10` means editor version 5.0, runtime update version 10. All runtime versions are compatible with the exports from the corresponding `major.minor` editor version.

### Maven

To add the spine-libgdx runtime to your Maven project, add this dependency:

```
<dependency>
	<groupId>com.esotericsoftware.spine</groupId>
	<artifactId>spine-libgdx</artifactId>
	<version>5.0.0</version>
</dependency>
```

For SNAPSHOT versions, add the SonaType Snapshot repository to your `pom.xml`:

```
<repositories>
	<repository>
		<id>nightlies</id>
		<url>https://central.sonatype.com/repository/maven-snapshots/</url>
	</repository>
</repositories>
```

### Gradle

To add the spine-libgdx runtime to your libGDX Gradle project, add the following dependencies to the `core` project in the `build.gradle` file at the root of your libGDX project:

```
project(":core") {
    apply plugin: "java"

    dependencies {
        implementation "com.badlogicgames.gdx:gdx:$gdxVersion"
        implementation "com.esotericsoftware.spine:spine-libgdx:5.0.+"
    }
}
```

Note that `5.0.+` will pull in the latest `-SNAPSHOT` release. Our snapshot releases are considered stable and based on the latest commit to the Spine Runtimes branch corresponding to the latest Spine Editor release version.

## Running the examples

Clone this repository and load the `spine-libgdx/build.gradle` file with IntelliJ IDEA or Eclipse. Alternatively, you can run `./gradlew eclipse` on the command line to generate Eclipse projects without having to use the Gradle build.

The `spine-libgdx-tests` project has various examples you can inspect and run.

## Building SkeletonViewer

To build SkeletonViewer, run:

```
./gradlew spine-libgdx:jar spine-skeletonviewer:jar
```

You can then find an uber-jar of SkeletonViewer in `spine-skeletonviewer/build/libs/spine-skeletonviewer.jar`. You can run it via `java -jar spine-skeletonviewer.jar` or double clicking it in the file explorer.

# Releasing

`spine-libgdx` and `spine-android` are released together. `spine-android` uses the version from `spine-libgdx/gradle.properties`.

1. Set the release version in `spine-libgdx/gradle.properties`:

```
version=5.0.0
```

Do not use `-SNAPSHOT` for a release.

2. Commit and push the release version:

```
git add spine-libgdx/gradle.properties
git commit -m "[libgdx][android] Release 5.0.0"
git push origin 5.0
```

3. Tag that commit and push the tag:

```
git tag spine-libgdx-5.0.0
git push origin spine-libgdx-5.0.0
```

The tag triggers the GitHub Actions release workflow. It verifies the tag version, publishes `spine-libgdx`, then publishes `spine-android`.

4. Check the workflow result and Maven Central.

If JReleaser fails before upload/validation, the artifacts were not published. If JReleaser uploads and validates successfully but later times out waiting for Central Portal's publishing step, the GitHub job may fail even though publishing still succeeds. Check Central Portal or Maven Central before retrying.

5. Bump to the next snapshot and push:

```
# spine-libgdx/gradle.properties
version=5.0.1-SNAPSHOT

git add spine-libgdx/gradle.properties
git commit -m "[libgdx][android] Begin 5.0.1-SNAPSHOT"
git push origin 5.0
```
