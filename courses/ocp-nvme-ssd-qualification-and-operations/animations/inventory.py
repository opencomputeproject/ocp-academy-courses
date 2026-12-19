"""Text inventory keyed to representative, legible film frames. Includes hardware silkscreen."""
import json
from pathlib import Path
root = Path(__file__).resolve().parent
labels = json.loads((root/'source/labels.json').read_text())
markers = {
 'm1s2': [(2.29,'nvme ssd'),(5.37,'nvmeDrive flash nand dram'),(11.66,'commands host target'),(17.5,'oneport host target')],
 'm1s4': [(2.7,'sectorQuestion short long'),(5.82,'msft short long'),(8.62,'short setB'),(10.59,'short setB bytesB'),(14.05,'long setA'),(18.95,'msft short setB bytesB long setA bytesA')],
 'm2s3': [(1.1,'slow'),(4.47,'host sq nvmeDrive appWait nand dram nvme'),(6.12,'sq cq appWait'),(10.1,'fetch latency appWait'),(14.19,'fetch latency update appWait'),(17.64,'host trace sq cq nvmeDrive counters fetch latency update appWait')],
 'm2s5': [(0.5,'timeout nvme ssd'),(4.57,'timeout identity example cbh newest cidA identify cidB get7 cidC get3 nand dram nvme'),(7.8,'fetched identity cbh cidB get7'),(9.72,'progress one'),(11.9,'valid zero'),(13.81,'time zero'),(15.38,'invalid'),(19.93,'fetched identity example cbh cidB get7 progress one valid zero time zero invalid traceNext')],
 'm3s3': [(1.44,'download host controller nand dram nvme'),(6.45,'staged slots slotOne protected'),(8.92,'slotTwo write slotThree write'),(10.64,'slotTwo write active'),(12.75,'commit slotTwo write active slotThree write'),(14.02,'commit action'),(16.84,'immediate action slotThree write active'),(20.07,'immediate action slots slotOne protected slotTwo write slotThree write active checkSlot')],
 'm3s5': [(1.18,'measured nvme nand dram'),(5.83,'driveName measurement'),(7.91,'verifier'),(11.99,'maker signedRef rim family'),(14.52,'driveName measurement verifier compare maker signedRef rim family'),(18.86,'driveName measurement serial record verifier compare maker signedRef rim family')]
}
def generate():
    films={k:[{'at_seconds':t,'text':' · '.join(' '.join(labels[key].split()) for key in names.split())} for t,names in v] for k,v in markers.items()}
    (root/'inventory.json').write_text(json.dumps(films,ensure_ascii=False,indent=2)+'\n')
if __name__ == '__main__':
    generate()
