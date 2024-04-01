# Dependencies
---------- -

Install following packages:

`
build-essential libosmium2-dev cmake
`

# Build
---------- - 
To build binaries run:


`mkdir build`

`cd build`

`cmake .. -DCMAKE_BUILD_TYPE=Release`

`make .`


# Usage
---------- -

To retrieve coastlines from osm file:

`./ship-routing-merger --osm-file planet-coastlinespbf-cleaned.osm.pbf -o coastlines.txt`

To create graph:

`./ship-routing-graph --coastlines-file coastlines.txt -o graph.txt -n 4000000`

To run benchmarks:

`./ship-routing-bench --graph-file graph.txt -j 1 -r 40`

For GUI first lauch server:

`./ship-routing-server --graph-file graph.txt --coastlines-file coastlines.txt`

Then, webpage:

`firefox index.html`