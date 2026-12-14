**rustless** - implementation of GNU Coreutils not in rust, but in **C++** and mainly tries to target SBASE support rather than full POSIX or GNU extension.

> [!WARNING]
> Don't replace your systems coreutils with 'rustless', because it is experimental project! Also some use cases can work not as with GNU coreutils.

---

### How to build

Just run 'make'. The output will be in ./bin/

### Supported utilities:

Partial support - most used use cases works

Sbase - sbase variant supported

POSIX - full POSIX-1.2017 supported

GNU0 - POSIX + some GNU extensions

GNU1 - full GNU extension

> [!NOTE]
> Some arguments may be not supported in the current version


| Utility | Supported? | Comment                                      |
| ------- | ---------- | -------------------------------------------- |
| cat     | Partial    |                                              |
| echo    | POSIX      |                                              |
| false   | POSIX      |                                              |
| true    | POSIX      |                                              |
| yes     | POSIX      |                                              |
| sleep   | POSIX      |                                              |
| pwd     | POSIX      |                                              |
| head    | partial    |                                              |
| ls      | partial    |                                              |
| nl      | partial    |                                              |
| mkdir   | partial    | symbolic (`u=rwx,go=rx`) modes not supported |
|         |            |                                              |
|         |            |                                              |
|         |            |                                              |
|         |            |                                              |
|         |            |                                              |
|         |            |                                              |
