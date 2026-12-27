<!-- Added by NightcapBrothers. -->
<div align="center">
  <img src="packaging/nightcapbrothers.png" alt="Ícone do NightcapBrothers" width="128">
  <h1>NightcapBrothers</h1>
  <p><b>Roblox no Linux, pensado para PCs modestos.</b></p>
  <p>Feito por dois irmãos brasileiros 🇧🇷</p>
  <p><a href="README.md">🇺🇸 Read in English</a></p>
</div>

> [!IMPORTANT]
> O NightcapBrothers **não é oficial**. Ele não é afiliado, aprovado nem mantido
> pela Roblox Corporation. O Roblox não vem junto: ele é baixado na primeira vez
> que você joga.

## 💜 De onde ele vem

O NightcapBrothers é um mod do
**[Nightcap](https://github.com/CoderDayton/nightcap)**, de CoderDayton e
colaboradores. O Nightcap veio do
[Mocktail](https://github.com/komaruworld/mocktail), de komaruworld.

O que faz o Roblox rodar no Linux é trabalho deles. Obrigado! Se você quer o
programa original, baixe em <https://github.com/CoderDayton/nightcap>.

## ✨ O que nós mudamos

- 🥔 **Três modos gráficos:** Batata (o mais leve), Equilibrado e Bonito (o mais
  pesado). "Meus ajustes" traz de volta os seus.
- 📐 **Resolução fácil de trocar:** de 320x240 até 1366x768, com opção de ocupar a
  tela toda.
- 🖼️ **Qualidade das texturas:** normal, baixa ou muito baixa. Precisa do Vulkan.
- 🎮 **Menu dentro do jogo:** aperte **F8**. Algumas mudanças só valem depois de
  reabrir o jogo, e o menu avisa.
- 📊 **Mais dados na tela:** processador, memória e tempo de cada quadro.
- 🎨 **Visual roxo e verde:** e você pode escolher as duas cores.
- 🌎 **Dois idiomas:** inglês e português do Brasil.
- ↩️ **Voltar ao padrão:** deixa os ajustes como novos, sem mexer no login, no
  idioma nem nas cores.
- 🐞 **Reportar problema:** monta um texto sobre o erro, que você lê antes de
  copiar.
- 🔔 **Aviso de versão nova:** só avisa. Nada é instalado sozinho.
- 🧹 **Menos menus:** tiramos as páginas de VR e Desempenho dos ajustes.

O desempenho depende do seu PC e do jogo. O Roblox não deixa desligar as
animações nem algumas partículas.

## 📦 Como instalar no Linux Mint 27

Ainda não temos um instalador pronto. Por enquanto, o seu PC monta o programa.
Você precisa de internet, de uns 4 GB livres e de um pouco de paciência: em PCs
modestos, demora.

**1.** Abra o **Terminal**.

**2.** Instale o que é preciso para montar. Ele vai pedir a sua senha:

```bash
sudo apt update
sudo apt install build-essential cmake git ninja-build pkg-config lld \
  libsdl3-dev libsdl3-ttf-dev libcurl4-openssl-dev libssl-dev \
  nlohmann-json3-dev libyaml-dev libpng-dev libelf-dev libminizip-dev \
  libcapstone-dev libgtk-4-dev libadwaita-1-dev libwebkitgtk-6.0-dev \
  libsecret-1-dev libutf8proc-dev libfontconfig1-dev libegl-dev \
  libvulkan-dev libplacebo-dev libavcodec-dev zlib1g-dev
```

**3.** Baixe o NightcapBrothers:

```bash
git clone --recurse-submodules https://github.com/sosa83297/nightcapbrothers.git
cd nightcapbrothers
```

**4.** Monte o programa. Esta é a parte demorada:

```bash
make build JOBS=2
```

**5.** Instale para o seu usuário:

```bash
make install PREFIX=$HOME/.local
```

**6.** Abra o **NightcapBrothers** pelo menu do Mint e clique em **Play**. Se ele
não aparecer no menu, saia da sua conta do Mint e entre de novo.

**Para pôr em português:** clique em **Appearance** e, em **Language**, escolha
**Português (Brasil)**.

> [!TIP]
> O jogo está lento? Na página **Jogo**, experimente o modo **Batata**. Na página
> **Gráficos**, compare **Vulkan** e **OpenGL**: o mais rápido muda de PC para PC.

## 🐞 Achou um problema?

1. No NightcapBrothers, abra a página **Sobre**.
2. Em **Reportar problema**, clique em **Reportar**.
3. Leia o texto e apague o que não quiser mostrar.
4. Clique em **Copiar e abrir o GitHub**.
5. Conte o que aconteceu, cole o texto com **Ctrl+V** e envie.

Você precisa de uma conta no GitHub. Se o programa não abrir, escreva direto nas
[Issues](https://github.com/sosa83297/NightcapBrothers/issues).

> [!WARNING]
> As Issues são públicas. Nunca coloque a sua senha, o seu login nem o registro
> completo do programa.

## 📄 Licença

O NightcapBrothers usa a [Licença Apache 2.0](LICENSE), a mesma do Nightcap e do
Mocktail. Os avisos dos autores originais continuam nos arquivos, e as peças de
outros projetos mantêm as suas próprias licenças.

"Roblox" é uma marca da Roblox Corporation.
