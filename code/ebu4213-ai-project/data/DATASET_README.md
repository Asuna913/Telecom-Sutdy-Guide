# TrashNet teaching dataset
Source: Gary Thung and Mindy Yang, TrashNet, https://github.com/garythung/trashnet
Archive source: https://raw.githubusercontent.com/garythung/trashnet/master/data/dataset-resized.zip
Downloaded and audited on 27 October 2026. Original: 2,527 JPEG images in six classes.
The teaching copy contains 2,521 original image files. Six images in three exact decoded-image pairs
had conflicting class labels and were removed from ALL splits. The excluded paths, source archive
SHA-256 and counts are in dataset_summary.json. No remaining labels were changed.

Prepared counts: cardboard 403, glass 498, metal 409, paper 594, plastic 480, trash 137.
Fixed split (seed 42, stratified): train 1,764; validation 378; test 379.
splits.csv is authoritative. Use all the supplied training images and do not recreate the split.
The sha256 column records the original JPEG bytes. Original filenames and RGB images are retained.
The starter loader resizes each image to 32x32 RGB and scales pixels to [0,1] in memory.

Food waste, hazardous waste, mixed plates and reusable dining ware are NOT learnt classes.
The original photographs use a controlled background; campus transfer is a separate small case study.
The test set measures six-class material classification; campus context and disposal rules are
evaluated separately. The dataset cannot establish real-world canteen sorting reliability.

Keep the original licence and attribution: TRASHNET_LICENSE.txt and TRASHNET_README.md.
Retain attribution when redistributing this teaching copy. The upstream repository presents an MIT
licence; the source files are supplied unchanged alongside this prepared dataset.
