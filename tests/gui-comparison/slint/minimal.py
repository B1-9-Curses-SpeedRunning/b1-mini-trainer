"""Build and package the Slint-only Windows x64 Release PoC."""
import argparse
import hashlib
import os
from pathlib import Path
import shutil
import subprocess
import tarfile
import zipfile

PROJECT = Path(__file__).resolve().parents[1]
ROOT = PROJECT.parents[1]
CACHE = ROOT / 'build/gui-comparison'
DELIVERY = ROOT / 'delivery/slint-minimal'


def source(repo, version, digest):
    name = repo.split('/')[-1] + '-' + version
    folder = CACHE / name
    archive = CACHE / (name + '.tar.gz')
    if not archive.exists():
        url = f'https://codeload.github.com/{repo}/tar.gz/refs/tags/v{version}'
        subprocess.run(['curl.exe', '-fsSL', '--retry', '2', url, '-o', archive], check=True)
    if hashlib.sha256(archive.read_bytes()).hexdigest() != digest:
        raise ValueError(f'SHA256 mismatch: {archive}')
    if not (folder / 'CMakeLists.txt').is_file():
        with tarfile.open(archive) as tar:
            # Windows builds need no symlinks from the docs, examples or license mirrors.
            tar.extractall(CACHE, members=(m for m in tar if m.isfile()), filter='data')
    return folder


def build(variant, slint, corrosion):
    static = variant == 'static'
    gpu = variant == 'femtovg'
    out = ROOT / 'build/slint-minimal' / variant
    env = dict(os.environ, CARGO_PROFILE_RELEASE_OPT_LEVEL='s', CARGO_PROFILE_RELEASE_LTO='fat',
               CARGO_PROFILE_RELEASE_CODEGEN_UNITS='1', CARGO_PROFILE_RELEASE_STRIP='symbols')
    if static:
        env['CARGO_TARGET_X86_64_PC_WINDOWS_MSVC_RUSTFLAGS'] = '-Ctarget-feature=+crt-static'
    subprocess.run([
        'cmake', '-S', slint / 'api/cpp', '-B', out, '-G', 'Visual Studio 16 2019', '-A', 'x64',
        f'-DFETCHCONTENT_SOURCE_DIR_CORROSION:PATH={corrosion.as_posix()}',
        f'-DCMAKE_INSTALL_PREFIX:PATH={out.as_posix()}/sdk', '-DSLINT_LIBRARY_CARGO_FLAGS=--locked',
        '-DSLINT_FEATURE_COMPILER=OFF', '-DSLINT_FEATURE_INTERPRETER=OFF',
        '-DSLINT_FEATURE_TESTING=OFF', '-DSLINT_FEATURE_SYSTEM_TRAY=OFF',
        '-DSLINT_FEATURE_BACKEND_LINUXKMS_LIBINPUT=OFF', '-DSLINT_FEATURE_RENDERER_SKIA=OFF',
        '-DSLINT_FEATURE_BACKEND_WINIT=ON', '-DSLINT_FEATURE_ACCESSIBILITY=ON',
        '-DSLINT_FEATURE_RENDERER_SOFTWARE=' + ('OFF' if gpu else 'ON'),
        '-DSLINT_FEATURE_RENDERER_FEMTOVG=' + ('ON' if gpu else 'OFF'),
        '-DBUILD_SHARED_LIBS=' + ('OFF' if static else 'ON'),
    ], env=env, check=True)
    subprocess.run(['cmake', '--build', out, '--config', 'Release', '--target', 'INSTALL'],
                   env=env, check=True)
    subprocess.run(['xmake', 'f', '-P', '.', '-p', 'windows', '-a', 'x64', '-m', 'release',
                    '--vs=2019', '--slint_variant=' + variant, '-o', 'build/' + variant],
                   cwd=PROJECT, check=True)
    subprocess.run(['xmake', '-P', '.', 'slint-poc'], cwd=PROJECT, check=True)

    binary = PROJECT / 'build' / variant / 'windows/x64/release'
    files = ['slint-poc.exe'] if static else ['slint-poc.exe', 'slint_cpp.dll', 'vcruntime140.dll']
    folder = DELIVERY / variant
    folder.mkdir(parents=True, exist_ok=True)
    if set(p.name for p in folder.iterdir()) - set(files):
        raise RuntimeError(f'Unexpected files in {folder}')
    for name in files:
        shutil.copy2(binary / name, folder / name)
    with zipfile.ZipFile(folder.with_suffix('.zip'), 'w', zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        for name in files:
            z.write(folder / name, name)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('variants', nargs='+', choices=['software', 'static', 'femtovg'])
    args = parser.parse_args()
    compiler = CACHE / 'slint/bin/slint-compiler.exe'
    if subprocess.check_output([compiler, '--version'], text=True).strip() != 'slint-compiler 1.19.1':
        raise RuntimeError('Expected the original Slint 1.19.1 SDK compiler')
    slint = source('slint-ui/slint', '1.19.1',
                   '9c921f375de12fcf8647ddf076cf13af579b5cff61db5800e378cbedea9bff19')
    corrosion = source('corrosion-rs/corrosion', '0.6.1',
                       'e9e95b1ee2bad52681f347993fb1a5af5cce458c5ce8a2636c9e476e4babf8e3')
    for variant in args.variants:
        build(variant, slint, corrosion)
