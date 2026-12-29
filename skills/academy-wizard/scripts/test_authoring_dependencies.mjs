// Run after npm ci. Pass course tool directories to check their installations too.
import assert from 'node:assert/strict';
import {existsSync, readFileSync} from 'node:fs';
import {createRequire} from 'node:module';
import path from 'node:path';
import {fileURLToPath, pathToFileURL} from 'node:url';

const dirs = process.argv.slice(2);
if (!dirs.length) dirs.push(fileURLToPath(new URL('../', import.meta.url)));
for (const dir of dirs) {
  const manifest = path.resolve(dir, 'package.json');
  const require = createRequire(manifest);
  const pkg = require(manifest);
  const deps = {...pkg.dependencies, ...pkg.devDependencies};
  const lock = JSON.parse(readFileSync(path.resolve(dir, 'package-lock.json'), 'utf8')).packages;
  assert.ok(deps.playwright || deps.sharp, dir);

  if (deps.playwright) {
    // An old lock can retain the full runner at the same version. Its bundled
    // Babel dependencies are invisible to npm audit.
    const installed = require('playwright/package.json');
    const locked = lock['node_modules/playwright'];
    assert.equal(locked.name, 'playwright-core', `${dir}: regenerate the stale Playwright lock entry`);
    assert.equal(installed.name, 'playwright-core', `${dir}: reinstall with npm ci`);
    assert.equal(installed.version, locked.version, dir);
    assert.equal(deps.playwright, 'npm:playwright-core@' + installed.version, dir);
    const root = path.dirname(require.resolve('playwright/package.json'));
    assert.ok(!existsSync(path.join(root, 'lib/transform/babelBundle.js')), dir);
    const entry = await import(pathToFileURL(path.join(root, 'index.mjs')));
    assert.equal(typeof entry.chromium.launch, 'function', dir);
    assert.equal(entry.chromium, require('playwright').chromium, dir);
  }

  if (deps.sharp) {
    const sharp = require('sharp');
    const fromSharp = createRequire(require.resolve('sharp'));
    const version = fromSharp('semver/package.json').version;
    assert.equal(sharp.versions.sharp, deps.sharp, dir);
    assert.equal(version, lock['node_modules/semver'].version, dir);
    assert.ok(fromSharp('semver').gte(version, '7.8.6'), `${dir}: Sharp resolved semver ${version}`);
  }
  console.log('PASS:', dir);
}
