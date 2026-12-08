---
layout: default
title: Release Notes
nav_order: 2
---

# Release Notes
{: .no_toc}

## Table of contents
{: .no_toc .text-delta}

- TOC
{:toc}

## Release 2-0-3

- **Build fix** -- Fixed C23 build issues.
- **Automated Dependencies** -- Set up cfg file for automated dependencies in downstream Makefiles
- **IOC Build Flag** -- Example IOC is now gated by BUILD_IOCS=NO, which can be changed with a CONFIG_SITE.local file

## Release 2-0-2

- **Updated display files** -- Updated autoconverted .bob files.
- **Documentation migration** -- Documentation moved to GitHub Pages.

## Release 2-0-1

- **Build fix** -- Minor code changes to address building issues on
  certain platforms.

## Release 2-0-0

- **GM10 support** -- Added support for the Yokogawa GM10 Digital
  Acquisition System. All modules are supported except the PID module
  GX90UT-02-11. Chaining of expansion units is not supported.

## Release 1-0-0

- **Initial release** -- First release of the synApps Yokogawa\_DAS
  module, providing support for the Yokogawa MW100 Digital Acquisition
  Unit. Developed using EPICS base 3.14.12.
