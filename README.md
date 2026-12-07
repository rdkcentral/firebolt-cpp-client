# firebolt-cpp-client
Implementation of Firebolt C++ Client.

## API Specifications

The public API and behaviour of the client are specified in [openspec/](openspec/README.md). Change the spec
together with the code and tests, and check it with `openspec validate --specs --strict`.

## API Test App

For usage instructions of the API test application, see:

- [test/api_test_app/README.md](test/api_test_app/README.md)

## Test Runner

Use `run-all-test.sh` to build and run unit/component tests locally.

Examples:

- `./run-all-test.sh`
- `./run-unit-tests.sh --unit-filter "ActionsUTest.*"`
- `./run-component-tests.sh --component-filter "*Localization*"`

### Testing Against Unreleased Transport Changes

`build.sh` is the single entry point for building the client, and `run-unit-tests.sh`
passes its transport options through. Choose the transport explicitly:

```bash
# build and install a transport checkout, then build/test the client against it
./run-unit-tests.sh --transport-src /path/to/firebolt-cpp-transport

# or use an existing transport install (contains lib/cmake/FireboltTransport)
./run-unit-tests.sh --transport-root /path/to/prefix
```

`--transport-src` installs into `build-dev/transport-install` and can be pointed at a
different checkout at any time. Either option enables the development mismatch
override, and CMake warns if the transport is below `.transport.version`. This
affects build-time package selection only; BitBake continues to control runtime
versions. If the client does not compile against the chosen transport, the build
fails; that is a real incompatibility to report, not something to work around.

For CI on paired pull requests, push the transport change to
`rdkcentral/firebolt-cpp-transport` using the **same branch name** as the client
PR. Apply the `paired-transport` label to the client PR to select this mode; if
the label is not available in the repository yet, create it once before
applying it. On the `labeled` event, CI clones that transport branch, installs
it into the build image, and builds/tests the client against it. If the
transport repository has no branch or tag with that name, CI uses the transport
`develop` branch instead. The image-build log records the resolved transport
ref and commit SHA.

This is opt-in. An unlabelled client PR and ordinary pushes to `develop` or
`main` continue to use the release archive pinned by `.transport.version`; they
do not discover or select a transport PR automatically. Use this mode only
while the required transport release is unpublished. To pair differently named
branches, manually run `main-workflow` and set `transport_ref` to the transport
branch or tag.

To return to the pinned release dependency, unset `FIREBOLT_TRANSPORT_ROOT` and
run `./run-unit-tests.sh --clean` to discard the cached development package path.

For the device websocket tunnel, use `setup-device-tunnel.sh`.
Before running it, export `DEVICE_SSH_USER`, `DEVICE_SSH_HOST`, and `DEVICE_SSH_PORT`.

## Lint

Use `lint.sh` to run the same clang-format lint that CI enforces.
It checks tracked `*.cpp` and `*.h` files using:

- `git ls-files -- '*.cpp' '*.h' | xargs clang-format --dry-run --Werror`

Examples:

- `./lint.sh`
- `./lint.sh --fix`
- `./lint.sh --local`
- `SKIP_DOCKER=1 ./lint.sh`

## Coverity

For Coverity build and fully unattended dependency bootstrap instructions, see:

- [COVERITY.md](COVERITY.md)
