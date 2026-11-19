# Contributing

## Starting out as a Developer

We recommend you start by running `make check` and `make coverage`. Then
find ways of improving the statistics here by writing new tests or managing
to pass more of the current ones.

It is not advisable to create new features with your first patch,
the source has had multiple regressions due to lack of testing and
how many features we are currently trying to support.

When submitting note that we defer to the linux style guide
[here](https://www.kernel.org/doc/html/v4.10/process/coding-style.html).
If you find it too difficult to both contribute your patch and keep within the guide,
we can adjust it to comply in the PR.

Where our files do not match this style, it is the core developers'
responsibility to repair this.

## Priorities

We have decided to set the main focus right now as SVG to and from
PES conversion, with a secondary target of PES to and from DST.
PES is one the most complex and capable formats and SVG can represent
everything within it and can be read with a text editor like a report.
DST is the most widely supported format so the output can be run on
non-Brother machines.

AIM: Produce features, tests and code coverage for the files:

* `embroidery.h`
* `format-col.c`
* `format-dst.c`
* `format-pec.c`
* `format-pes.c`
* `format-svg.c`
* `svg-parser.c`

NOTE: we will, by default, be using COL for the color file.

## SVG as an Intermediate Representation

Libembroidery aims to be the sole dependancy for projects dealing
with the basic conversion between machine embroidery file types.
SVG is a necessary source and target format: it allows us to
view machine embroidery patterns as images and design patterns as
vector images. Therefore, we need to supply our own robust SVG parser
and that is being developed in "svg-parser.c".

Once the SVG parser is effective, SVG can function as way of
representing the pattern in transit between file types similar to
an intermediate representation like GIMPLE in GCC. In practice,
this IR file would not be printed during execution, but would allow
us a plain text output of all of the data in EmbPattern for testing.

Without arguments, passing a non-SVG file to `sew` would supply our
SVG IR file:

    $ sew image.pes

which would return no output on stdout and a file "image.svg" in
the same directory.

An SVG file should be marked as a pattern, in the absence of the
marking it should be treated as repesenting an image. When processing
an SVG (image) to an SVG (embroidery design) the same call would be:

    $ sew image.svg

returning instead "image-as-pattern.svg" to clarify that the file has
been altered. Warning: if the file already exists, it will be overwritten.

