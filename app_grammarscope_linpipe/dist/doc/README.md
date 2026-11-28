![GrammarScope](logo.png)

# GrammarScope LinPipe

## What it does

Parses sentences and analyses their syntactic structures (in the form of labelled dependencies). Based on [LinPipe](http://ufal.mff.cuni.cz/linpipe) machine learning framework.

## Screencast

* [screencast (graph mode)](https://youtu.be/zmOHILBI6NU)
* [screeencast (text mode)](https://youtu.be/yQQJCgIbG1M)

## Key words

Keys: LinPipe, dependency parser, ML, Machine learning, NLU, natural language understanding, AI, neural network, Universal dependencies.

## How to load you own models

A script is provided [here](https://sourceforge.net/projects/grammarscope-linpipe/files/tools/) that packs the data from LinPipe-provided models

### Layout

* _pack-models.sh_
* __models__
    * chinese-gsd-ud-2.3-181115.linpipe
    * ...
* __sentences__ (samples, one sentence per line)
    * Chinese

    * ...
* __out-models__ (created)
    * __download__ (created)
        * content (created as a TOC of downloadable files)

        * ...
    * ...

### Zipped pack

The packed model file should contain:

* model.linpipe (actual model)
* samples (sample sentences)
* model (meta data)
* md5sum.txt (md5 check sum of files)

### How to download

Run local webserver in the _download_ directory that contains the packages and the _content_ file:
> python3 -m http.server 1313

In the app, change Settings | Download | Model source to http://somehost:1313 where _somehost_ is the name of the host that stores the packages.

In the app menu, choose Model | Download

The list of available files should appear in a dialog box. Choose one. Proceed to download.

When downloading completes successfully, press Deploy.
