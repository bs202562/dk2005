"""Train the 4x subpixel regressor on binary records from Sprite32Tests --dataset."""
from pathlib import Path
import torch
from torch import nn

torch.manual_seed(2005)
torch.set_num_threads(3)
data = torch.frombuffer(bytearray(Path("training.bin").read_bytes()), dtype=torch.uint8)
data = data.view(-1, 25).float()
data -= data[:, 4:5].clone()
data /= data[:, :9].abs().amax(1, keepdim=True).clone().clamp_min(8)
features = torch.cat((data[:, :4], data[:, 5:9]), 1)
labels = data[:, 9:]
net = nn.Sequential(nn.Linear(8, 32, bias=False), nn.ReLU(),
                    nn.Linear(32, 24, bias=False), nn.ReLU(),
                    nn.Linear(24, 16, bias=False))
optimizer = torch.optim.Adam(net.parameters(), lr=.006)
train = len(data) - 10000
for step in range(6000):
    indices = torch.randint(train, (1024,))
    x, y = features[indices], labels[indices]
    # A sparse set of inclined edges teaches the network about hard sprite silhouettes.
    t = torch.arange(-6, 6) + .5
    a = torch.rand(256, 1, 1) * 6.2831853
    edge = (t * a.cos() + t[:, None] * a.sin() + torch.rand_like(a) * 5 - 2.5 > 0).float()
    coarse = edge.view(-1, 3, 4, 3, 4).mean((2, 4)).flatten(1)
    x = torch.cat([x, torch.cat((coarse[:, :4], coarse[:, 5:]), 1) - coarse[:, 4:5]])
    y = torch.cat([y, edge[:, 4:8, 4:8].flatten(1) - coarse[:, 4:5]])
    loss = (net(x) - y).abs().mean()
    optimizer.zero_grad()
    loss.backward()
    optimizer.step()
    if step in [3500, 5000]:
        optimizer.param_groups[0]['lr'] *= .25
    if step % 1000 == 999:
        print(step+1, loss.item(), flush=True)

with torch.no_grad():
    diff = (net(features[train:]) - labels[train:]).abs().mean()
    print("Samples", len(data), "validation MAE", diff.item(), "point MAE", labels[train:].abs().mean().item())
    assert torch.isfinite(diff) and diff < labels[train:].abs().mean()
    with (Path(__file__).parent / "HD" / "subpixel.bin").open("wb") as f:
        for layer in net:
            if isinstance(layer, nn.Linear):
                f.write(layer.weight.numpy().astype("<f4").tobytes())
